#include "zumbikea/entities/kind.hpp"

#include <zumbikea/entities/zombie/motor.hpp>
#include <zumbikea/runner/runner.hpp>

namespace Zumbikea {
	namespace Runner {
		void Runner::run() {
			time++;

			auto zombie_ids = world_->get_all_zombies_id();

			for (auto id : zombie_ids) {
				Entities::Zombie::Motor::tick(Entities::IdWithKind{.id = id, .kind = Entities::Kind::ZOMBIE}, *world_);
			}
		}
	} // namespace Runner
} // namespace Zumbikea