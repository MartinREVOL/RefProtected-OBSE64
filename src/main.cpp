#include <OBSE/OBSE.h>
#include <RE/Oblivion.h>

#include "CallSite.h"
#include "MarkerFile.h"

#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

namespace
{
	// Addresses for Oblivion Remastered 1.512.105 (Steam), taken from RefProtected 1.x.
	// OBSE64 refuses to load this DLL on any other game version.
	constexpr std::size_t kIsEssential = 0x065B0D10;

	struct Block
	{
		const char* name;
		std::size_t offset;
		std::size_t size;
	};

	// Each block contains one call to IsEssential(Actor*).
	constexpr Block kDeathDecision{ "death decision", 0x065B9538, 0x10 };
	constexpr Block kCrosshairIcon{ "crosshair icon", 0x06580616, 0x19 };
	// When an actor is alive again, the game tells Unreal whether they were unconscious or resurrected.
	constexpr Block kGettingUp{ "getting up", 0x065C8831, 0x0D };

	using IsEssential_t = bool(RE::Actor*);
	IsEssential_t* g_isEssential = nullptr;

	std::filesystem::path             g_markerFolder;
	std::vector<RE::TESBoundObject*>  g_markers;
	std::atomic_bool                  g_ready{ false };  // g_markers is never modified once this is true

	bool HasMarker(const RE::Actor* a_actor)
	{
		// The player is skipped: a marker can reach them through inventory sharing.
		if (!a_actor || a_actor->IsPlayerRef() || !g_ready.load(std::memory_order_acquire))
			return false;

		return std::ranges::any_of(g_markers, [&](auto* a_item) {
			return a_actor->GetItemCountInContainer(a_item) > 0;
		});
	}

	bool IsEssentialOrMarked(RE::Actor* a_actor)
	{
		return g_isEssential(a_actor) || HasMarker(a_actor);
	}

	std::optional<std::uintptr_t> FindCallSite(const Block& a_block)
	{
		const auto address = REL::Offset(a_block.offset).address();
		const auto position = RefProtected::FindCall(
			reinterpret_cast<const std::uint8_t*>(address), a_block.size, address, REL::Offset(kIsEssential).address());
		if (!position) {
			REX::ERROR("{}: unexpected game code at {:X}", a_block.name, a_block.offset);
			return std::nullopt;
		}
		return address + *position;
	}

	bool InstallHooks()
	{
		// Check every place before changing any of them.
		const auto death = FindCallSite(kDeathDecision);
		const auto icon = FindCallSite(kCrosshairIcon);
		const auto gettingUp = FindCallSite(kGettingUp);
		if (!death || !icon || !gettingUp) {
			REX::ERROR("nothing was patched. Is the old RefProtected 1.x runtime still installed?");
			return false;
		}

		g_isEssential = reinterpret_cast<IsEssential_t*>(REL::Offset(kIsEssential).address());

		auto& trampoline = REL::GetTrampoline();
		trampoline.write_call<5>(*death, IsEssentialOrMarked);
		trampoline.write_call<5>(*icon, IsEssentialOrMarked);
		trampoline.write_call<5>(*gettingUp, IsEssentialOrMarked);
		REX::INFO("3 hooks installed");
		return true;
	}

	bool IsItem(const RE::TESForm* a_form)
	{
		switch (a_form->formType.get()) {
		case RE::FormType::Apparatus:
		case RE::FormType::Armor:
		case RE::FormType::Book:
		case RE::FormType::Clothing:
		case RE::FormType::Ingredient:
		case RE::FormType::Misc:
		case RE::FormType::Weapon:
		case RE::FormType::Ammo:
		case RE::FormType::SoulGem:
		case RE::FormType::KeyMaster:
		case RE::FormType::AlchemyItem:
		case RE::FormType::SigilStone:
			return true;
		default:
			return false;
		}
	}

	void AddMarker(const RefProtected::MarkerEntry& a_entry)
	{
		auto* data = RE::TESDataHandler::GetSingleton();
		if (!data)
			return;

		for (const auto* file : data->listFiles) {
			if (!file || !file->IsActive() || !RefProtected::EqualsNoCase(file->GetFilename(), a_entry.file))
				continue;

			const auto formID = (static_cast<std::uint32_t>(file->GetCompileIndex()) << 24) | a_entry.localID;
			auto*      form = RE::TESForm::LookupByID(formID);
			if (!form || !IsItem(form)) {
				REX::ERROR("  {}|{:06X}: {}", a_entry.file, a_entry.localID, form ? "this form is not an item" : "no such form");
				return;
			}

			auto* item = static_cast<RE::TESBoundObject*>(form);
			if (std::ranges::find(g_markers, item) == g_markers.end())
				g_markers.push_back(item);
			REX::INFO("  {}|{:06X}: ok, form {:08X}", a_entry.file, a_entry.localID, formID);
			return;
		}
		REX::INFO("  {}|{:06X}: skipped, this mod is not loaded", a_entry.file, a_entry.localID);
	}

	void LoadMarkers()
	{
		std::error_code error;
		for (const auto& entry : std::filesystem::directory_iterator(g_markerFolder, error)) {
			if (!RefProtected::EqualsNoCase(entry.path().extension().string(), ".txt"))
				continue;

			REX::INFO(L"reading {}", entry.path().filename().wstring());
			std::ifstream stream(entry.path());
			std::string   line;
			for (int number = 1; std::getline(stream, line); ++number) {
				std::optional<RefProtected::MarkerEntry> marker;
				switch (RefProtected::ParseMarkerLine(line, marker)) {
				case RefProtected::LineKind::kEntry:
					AddMarker(*marker);
					break;
				case RefProtected::LineKind::kInvalid:
					REX::ERROR("  line {}: expected something like MyMod.esp|000ABC", number);
					break;
				default:
					break;
				}
			}
		}
		if (error)
			REX::INFO("no marker folder found (OBSE/Plugins/RefProtected)");

		REX::INFO("{} marker item(s) active", g_markers.size());
		g_ready.store(true, std::memory_order_release);
	}

	void OnMessage(OBSE::MessagingInterface::Message* a_message)
	{
		if (a_message->type == OBSE::MessagingInterface::kDataLoaded && !g_ready)
			LoadMarkers();
	}
}

OBSE_PLUGIN_LOAD(const OBSE::LoadInterface* a_obse)
{
	OBSE::Init(a_obse, { .trampoline = true, .trampolineSize = 64 });

	// OBSE64 sets the working directory to Binaries/Win64 before loading plugins.
	std::error_code error;
	g_markerFolder = std::filesystem::absolute("OBSE/Plugins/RefProtected", error);

	const auto* messaging = OBSE::GetMessagingInterface();
	if (!messaging || !messaging->RegisterListener(OnMessage)) {
		REX::ERROR("could not register for OBSE64 messages");
		return false;
	}

	return InstallHooks();
}
