#include "zumbikea/entities/kind.hpp"
#include "zumbikea/entities/zombie/zombie.hpp"
#include "zumbikea/map/entry.hpp"

#include <cassert>
#include <functional>
#include <stdexcept>
#include <utility>
#include <zumbikea/world/world.hpp>

namespace Zumbikea {
	namespace World {
		Map::Entry World::to_entry(const Entities::Zombie::Zombie &zombie) {
			return {.id = zombie.get_id_with_kind(), .position = zombie.position};
		}

		bool World::has(Entities::IdWithKind id) const {
			if (id.kind == Entities::Kind::ZOMBIE) {
				return zombies.has(id.id);
			} else if (id.kind == Entities::Kind::HUMAN) {
				throw std::runtime_error("Not implemented yet");
			}
			std::unreachable();
		}

		bool World::add(Entities::Zombie::Zombie &&zombie) {
			const auto entry = to_entry(zombie);

			if (!map.is_acceptable(entry)) {
				return false;
			}

			const auto has_been_added_to_storage = zombies.add(std::move(zombie));

			if (!has_been_added_to_storage) {
				return false;
			}

			const auto has_been_added_to_map = map.add(entry);
			assert(has_been_added_to_map);

			return true;
		}

		bool World::remove(Entities::IdWithKind id) {
			if (!has(id)) {
				return false;
			}

			if (id.kind == Entities::Kind::ZOMBIE) {
				const auto has_been_removed_from_storage = zombies.remove(id.id);
				const auto has_been_removed_from_map     = map.remove(id);
				assert(has_been_removed_from_map);
				assert(has_been_removed_from_storage);
				return true;
			} else if (id.kind == Entities::Kind::HUMAN) {
				throw std::runtime_error("Not implemented yet");
			}
			std::unreachable();
		}

		std::vector<std::reference_wrapper<const Entities::Zombie::Zombie>> World::get_all_zombies() const {
			return zombies.get_all_zombies();
		}

		std::vector<std::reference_wrapper<Entities::Zombie::Zombie>> World::get_all_zombies() {
			return zombies.get_all_zombies();
		}


	} // namespace World
} // namespace Zumbikea