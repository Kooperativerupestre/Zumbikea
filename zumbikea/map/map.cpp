#include "zumbikea/entities/kind.hpp"
#include "zumbikea/map/entry.hpp"
#include "zumbikea/math/vec.hpp"

#include <cstddef>
#include <optional>
#include <zumbikea/map/map.hpp>

namespace Zumbikea {
	namespace Map {
		bool Map::overlapps(Math::Vec2 position) const {
			for (std::size_t i = 0; i < entries.size(); i++) {
				if (entries[i].position == position) {
					return true;
				}
			}
			return false;
		}

		bool Map::exists(Entities::IdWithKind id) const {
			for (std::size_t i = 0; i < entries.size(); i++) {
				if (entries[i].id == id) {
					return true;
				}
			}
			return false;
		}

		bool Map::is_acceptable(Entry entry) const {
			if (exists(entry.id) || overlapps(entry.position)) {
				return false;
			}
			return true;
		}

		bool Map::add(Entry entry) {
			if (!is_acceptable(entry)) {
				return false;
			}
			entries.push_back(entry);
			return true;
		}

		bool Map::remove(Entities::IdWithKind id) {
			std::optional<std::size_t> index = std::nullopt;

			for (std::size_t i = 0; i < entries.size(); i++) {
				if (entries[i].id == id) {
					index = i;
					break;
				}
			}
			if (index) {
				entries.erase(entries.begin() + index.value());
				return true;
			}
			return false;
		}

		bool Map::remove(Math::Vec2 position) {
			std::optional<std::size_t> index = std::nullopt;

			for (std::size_t i = 0; i < entries.size(); i++) {
				if (entries[i].position == position) {
					index = i;
					break;
				}
			}
			if (index) {
				entries.erase(entries.begin() + index.value());
				return true;
			}
			return false;
		}
	} // namespace Map
} // namespace Zumbikea