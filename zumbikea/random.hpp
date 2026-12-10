#pragma once
#include <concepts>
#include <limits>
#include <random>

namespace Zumbikea {
	namespace Random {

		std::random_device rd;
		std::mt19937_64    generator{rd()};

		template <std::integral T>
			requires(!std::same_as<T, bool>)
		T gen() {
			return std::uniform_int_distribution<T>(std::numeric_limits<T>::min(),
													std::numeric_limits<T>::max())(generator);
		}
	} // namespace Random
} // namespace Zumbikea