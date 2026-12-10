#pragma once

#include "zumbikea/entities/kind.hpp"
#include "zumbikea/math/vec.hpp"

namespace Zumbikea {
	namespace Map {
		struct Entry {
				Entities::IdWithKind id;
				Math::Vec2           position;
		};
	} // namespace Map
} // namespace Zumbikea