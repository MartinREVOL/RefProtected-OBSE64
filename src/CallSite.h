#pragma once
// Finds the one "call rel32" to a known function inside a small block of game code.
// Refusing to patch when it is not found is what keeps a game update from turning into a crash.

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>

namespace RefProtected
{
	inline std::optional<std::size_t> FindCall(const std::uint8_t* a_code, std::size_t a_size, std::uintptr_t a_codeAddress, std::uintptr_t a_target)
	{
		std::optional<std::size_t> found;
		for (std::size_t i = 0; i + 5 <= a_size; ++i) {
			if (a_code[i] != 0xE8)
				continue;

			std::int32_t displacement = 0;
			std::memcpy(&displacement, a_code + i + 1, sizeof(displacement));
			if (a_codeAddress + i + 5 + static_cast<std::intptr_t>(displacement) != a_target)
				continue;

			if (found)
				return std::nullopt;  // ambiguous
			found = i;
		}
		return found;
	}
}
