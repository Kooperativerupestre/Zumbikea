#pragma once


#include "zumbikea/id.hpp"

#include <cstdint>

namespace Zumbikea {
	namespace Entities {
		enum class Kind : uint8_t {
			HUMAN,
			ZOMBIE
		};

		struct IdWithKind {
				Core::Id id;
				Kind     kind;

				bool operator==(const IdWithKind &other) const noexcept = default;
		};
	} // namespace Entities
} // namespace Zumbikea