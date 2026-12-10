#pragma once

#include <stdexcept>
#include <string>

namespace Zumbikea {
	class ZumbikeaError : public std::runtime_error {
		public:

			ZumbikeaError(const std::string &message)
				: std::runtime_error(message) {}
	};
} // namespace Zumbikea