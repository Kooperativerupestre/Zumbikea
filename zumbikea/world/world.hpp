#pragma once

#include "zumbikea/entities/kind.hpp"
#include "zumbikea/entities/zombie/zombie.hpp"
#include "zumbikea/map/entry.hpp"
#include "zumbikea/map/map.hpp"

#include <functional>
#include <vector>

namespace Zumbikea {
	namespace World {


		class World {
			private:

				Map::Map                        map;
				Entities::Zombie::ZombieStorage zombies;

				static Map::Entry to_entry(const Entities::Zombie::Zombie &zombie);

			public:

				bool has(Entities::IdWithKind id) const;
				bool add(Entities::Zombie::Zombie &&zombie);
				bool remove(Entities::IdWithKind id);

				std::vector<std::reference_wrapper<const Entities::Zombie::Zombie>> get_all_zombies() const;
		};
	} // namespace World
} // namespace Zumbikea