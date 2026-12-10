#pragma once
#include "zumbikea/entities/kind.hpp"
#include "zumbikea/world/world.hpp"

#include <zumbikea/id.hpp>

namespace Zumbikea {
	namespace Entities {
		namespace Zombie {
			namespace Motor {
				bool disappear(IdWithKind id, World::World &world);
				// Returns whether the zombie died
				bool tick(Zombie &zombie, World::World &world);
			} // namespace Motor
		} // namespace Zombie
	} // namespace Entities
} // namespace Zumbikea