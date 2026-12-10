#include "zumbikea/entities/zombie/motor.hpp"

#include "zumbikea/entities/kind.hpp"

#include <cassert>
#include <zumbikea/entities/zombie/physiology.hpp>

namespace Zumbikea {
	namespace Entities {
		namespace Zombie {
			bool Motor::disappear(IdWithKind id, World::World &world) {
				return world.remove(id);
			}

			bool Motor::tick(Zombie &zombie, World::World &world) {
				if (Physiology::is_dead(zombie)) {
					const auto has_been_disappeared = disappear(zombie.get_id_with_kind(), world);
					assert(has_been_disappeared);
					return true;
				}

				zombie.position.x += 50;
				zombie.position.y += 50;
				return false;
			}
		} // namespace Zombie
	} // namespace Entities
} // namespace Zumbikea
