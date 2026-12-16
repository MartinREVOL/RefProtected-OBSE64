#pragma once
// Parses the marker files shipped by follower mods. No game code here, so it can be unit tested anywhere.

#include <charconv>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace RefProtected
{
	struct MarkerEntry
	{
		std::string   file;     // "My Mod.esp"
		std::uint32_t localID;  // form ID without its load order byte
	};

	inline std::string_view Trim(std::string_view a_text)
	{
		constexpr std::string_view blanks{ " \t\r\n" };
		const auto first = a_text.find_first_not_of(blanks);
		if (first == std::string_view::npos)
			return {};
		return a_text.substr(first, a_text.find_last_not_of(blanks) - first + 1);
	}

	inline bool EqualsNoCase(std::string_view a_lhs, std::string_view a_rhs)
	{
		const auto lower = [](char a_char) { return a_char >= 'A' && a_char <= 'Z' ? static_cast<char>(a_char + 32) : a_char; };
		if (a_lhs.size() != a_rhs.size())
			return false;
		for (std::size_t i = 0; i < a_lhs.size(); ++i)
			if (lower(a_lhs[i]) != lower(a_rhs[i]))
				return false;
		return true;
	}

	enum class LineKind
	{
		kEmpty,
		kEntry,
		kInvalid
	};

	// Expected line: "My Mod.esp|000ABC", optionally followed by a comment starting with # or ;
	inline LineKind ParseMarkerLine(std::string_view a_line, std::optional<MarkerEntry>& a_out)
	{
		a_out.reset();
		if (a_line.starts_with("\xEF\xBB\xBF"))  // UTF-8 byte order mark written by some editors
			a_line.remove_prefix(3);

		a_line = Trim(a_line);
		if (a_line.empty() || a_line.front() == '#' || a_line.front() == ';')
			return LineKind::kEmpty;

		const auto bar = a_line.find('|');
		if (bar == std::string_view::npos)
			return LineKind::kInvalid;

		const auto file = Trim(a_line.substr(0, bar));
		auto       id = a_line.substr(bar + 1);
		if (const auto comment = id.find_first_of("#;"); comment != std::string_view::npos)
			id = id.substr(0, comment);
		id = Trim(id);
		if (id.starts_with("0x") || id.starts_with("0X"))
			id.remove_prefix(2);

		if (file.empty() || id.empty() || id.size() > 8)
			return LineKind::kInvalid;

		std::uint32_t value = 0;
		const auto [end, error] = std::from_chars(id.data(), id.data() + id.size(), value, 16);
		if (error != std::errc{} || end != id.data() + id.size())
			return LineKind::kInvalid;

		value &= 0x00FFFFFF;  // the Construction Set shows the load order byte, which changes per player
		if (!value)
			return LineKind::kInvalid;

		a_out = MarkerEntry{ std::string(file), value };
		return LineKind::kEntry;
	}
}
