#include "zumbikea/entities/zombie/zombie.hpp"

#include "zumbikea/id.hpp"

#include <utility>

namespace Zumbikea::Entities::Zombie {
	Zombie make_zombie(std::optional<Life> life, std::optional<Core::Id> id, Math::Vec2 position) {
		if (!life.has_value()) {
			life = Life{100, 100};
		}

		if (!id.has_value()) {
			id = Core::gen_id();
		}

		return Zombie{life.value(), id.value(), position};
	}

	ZombieStorage::ZombieStorage() = default;

	bool ZombieStorage::has(Core::Id id) const {
		return zombies.contains(id);
	}

	Zombie* ZombieStorage::get(Core::Id id) {
		if (!has(id)) {
			return nullptr;
		}

		return zombies.at(id).get();
	}

	const Zombie* ZombieStorage::get(Core::Id id) const {
		if (!has(id)) {
			return nullptr;
		}

		return zombies.at(id).get();
	}

	bool ZombieStorage::remove(Core::Id id) {
		if (!has(id)) {
			return false;
		}

		zombies.erase(id);
		return true;
	}

	bool ZombieStorage::add(Zombie &&zombie) {
		if (has(zombie.id)) {
			return false;
		}

		zombies.emplace(zombie.id, std::make_unique<Zombie>(std::move(zombie)));
		return true;
	}

	std::size_t ZombieStorage::size() const {
		return zombies.size();
	}

	std::vector<std::reference_wrapper<Zombie>> ZombieStorage::get_all_zombies() {
		std::vector<std::reference_wrapper<Zombie>> references;
		references.reserve(zombies.size());

		for (auto &[_, zombie] : zombies) {
			references.push_back(std::ref(*zombie));
		}

		return references;
	}

	std::vector<std::reference_wrapper<const Zombie>> ZombieStorage::get_all_zombies() const {
		std::vector<std::reference_wrapper<const Zombie>> references;
		references.reserve(zombies.size());

		for (const auto &[_, zombie] : zombies) {
			references.push_back(std::ref(*zombie));
		}

		return references;
	}

	std::vector<Core::Id> ZombieStorage::get_all_ids() const {
		std::vector<Core::Id> ids;

		ids.reserve(zombies.size());
		for (const auto &[id, _] : zombies) {
			ids.push_back(id);
		}
		return ids;
	}
} // namespace Zumbikea::Entities::Zombie
