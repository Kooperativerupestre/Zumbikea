#pragma once

#include "zumbikea/entities/zombie/zombie.hpp"

namespace Zumbikea {
	namespace Entities {
		namespace Zombie {
			namespace Physiology {
				inline bool is_dead(const Zombie &zombie) {
					return zombie.life.is_zero();
				}
			} // namespace Physiology
		} // namespace Zombie
	} // namespace Entities
} // namespace Zumbikea