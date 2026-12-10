#include "zumbikea/entities/zombie/motor.hpp"

#include "zumbikea/entities/kind.hpp"
#include "zumbikea/error.hpp"

#include <cassert>
#include <zumbikea/entities/zombie/physiology.hpp>

namespace Zumbikea {
	namespace Entities {
		namespace Zombie {
			bool Motor::disappear(IdWithKind id, World::World &world) {
				return world.remove(id);
			}

			bool Motor::tick(IdWithKind id, World::World &world) {
				auto z = world.get_zombie(id);
				if (z == nullptr) [[unlikely]] {
					throw ZumbikeaError("Cannot call Zombie::Motor::tick with an inexistent id");
				}
				auto &zombie = *z;
				if (Physiology::is_dead(zombie)) {
					const auto has_been_disappeared = disappear(zombie.get_id_with_kind(), world);
					assert(has_been_disappeared);
					return true;
				}

				zombie.position.x += 1;
				zombie.position.y += 1;
				return false;
			}
		} // namespace Zombie
	} // namespace Entities
} // namespace Zumbikea
