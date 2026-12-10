#pragma once

#include "zumbikea/entities/kind.hpp"
#include "zumbikea/entities/types.hpp"
#include "zumbikea/id.hpp"
#include "zumbikea/math/vec.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

namespace Zumbikea {
	namespace Entities {
		namespace Zombie {
			struct Zombie {
					Life       life;
					Core::Id   id;
					Math::Vec2 position;

					Zombie(Life life, Core::Id id, Math::Vec2 position)
						: life(life)
						, id(id)
						, position(position) {}

					Zombie(const Zombie &)            = delete;
					Zombie &operator=(const Zombie &) = delete;

					Zombie(Zombie &&) noexcept            = default;
					Zombie &operator=(Zombie &&) noexcept = default;

					IdWithKind get_id_with_kind() const {
						return {.id = id, .kind = Kind::ZOMBIE};
					}
			};

			Zombie make_zombie(std::optional<Life> life, std::optional<Core::Id> id, Math::Vec2 position);

			class ZombieStorage {
				private:

					std::unordered_map<Core::Id, std::unique_ptr<Zombie>> zombies;

				public:

					ZombieStorage();

					bool          has(Core::Id id) const;
					Zombie*       get(Core::Id id);
					const Zombie* get(Core::Id id) const;
					bool          remove(Core::Id id);
					bool          add(Zombie &&zombie);
					std::size_t   size() const;

					std::vector<std::reference_wrapper<Zombie>>       get_all_zombies();
					std::vector<std::reference_wrapper<const Zombie>> get_all_zombies() const;
					std::vector<Core::Id>                             get_all_ids() const;
			};
		} // namespace Zombie
	} // namespace Entities
} // namespace Zumbikea