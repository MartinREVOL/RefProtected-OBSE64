#include "../src/CallSite.h"
#include "../src/MarkerFile.h"
#include <cstdio>
#include <vector>
using namespace RefProtected;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAIL line %d: %s\n", __LINE__, #x); ++failures; } } while (0)

static void Put32(std::vector<std::uint8_t>& c, std::size_t at, std::int64_t v) { auto d = static_cast<std::int32_t>(v); std::memcpy(&c[at], &d, 4); }

int main()
{
	std::optional<MarkerEntry> e;
	CHECK(ParseMarkerLine("Advanced Followers.esp|000ABC", e) == LineKind::kEntry && e->file == "Advanced Followers.esp" && e->localID == 0xABC);
	CHECK(ParseMarkerLine("\xEF\xBB\xBF A.esp | 0x05000abc ; note\r", e) == LineKind::kEntry && e->file == "A.esp" && e->localID == 0xABC);
	CHECK(ParseMarkerLine("", e) == LineKind::kEmpty && !e);
	CHECK(ParseMarkerLine("  # comment", e) == LineKind::kEmpty);
	for (auto bad : { "A.esp", "|000ABC", "A.esp|", "A.esp|XYZ", "A.esp|12 34", "A.esp|123456789", "A.esp|01000000" })
		CHECK(ParseMarkerLine(bad, e) == LineKind::kInvalid && !e);
	CHECK(EqualsNoCase("My Mod.ESP", "my mod.esp") && !EqualsNoCase("a", "ab"));

	// The two blocks, rebuilt from the instructions described by RefProtected 1.x.
	const std::uintptr_t base = 0x140000000, essential = base + 0x065B0D10;
	const std::uintptr_t death = base + 0x065B9538, icon = base + 0x06580616;
	std::vector<std::uint8_t> d{ 0x48,0x8B,0xCE, 0xE8,0,0,0,0, 0x84,0xC0, 0x0F,0x84,0,0,0,0 };
	CHECK(d.size() == 0x10);
	Put32(d, 4, static_cast<std::int64_t>(essential) - static_cast<std::int64_t>(death + 8));
	CHECK(FindCall(d.data(), d.size(), death, essential) == 3u);
	std::vector<std::uint8_t> c{ 0x48,0x85,0xDB, 0x0F,0x84,0,0,0,0, 0x48,0x8B,0xCB, 0xE8,0,0,0,0, 0x84,0xC0, 0x0F,0x84,0,0,0,0 };
	CHECK(c.size() == 0x19);
	Put32(c, 13, static_cast<std::int64_t>(essential) - static_cast<std::int64_t>(icon + 17));
	CHECK(FindCall(c.data(), c.size(), icon, essential) == 12u);

	CHECK(!FindCall(d.data(), d.size(), death + 1, essential));          // shifted by an update
	auto old = d; old[0] = 0xE9; for (int i = 5; i < 16; ++i) old[i] = 0x90;
	CHECK(!FindCall(old.data(), old.size(), death, essential));          // already patched by 1.x
	std::printf(failures ? "%d failure(s)\n" : "all tests passed\n", failures);
	return failures != 0;
}
