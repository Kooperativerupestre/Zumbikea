#pragma once

#include "zumbikea/entities/kind.hpp"
#include "zumbikea/map/entry.hpp"
#include "zumbikea/math/vec.hpp"

#include <vector>

namespace Zumbikea {
	namespace Map {
		class Map {
			private:

				std::vector<Entry> entries;

			public:

				bool overlapps(Math::Vec2 position) const;
				bool exists(Entities::IdWithKind id) const;

				bool is_acceptable(Entry entry) const;
				bool add(Entry entry);
				bool remove(Entities::IdWithKind id);
				bool remove(Math::Vec2 position);
		};
	} // namespace Map
} // namespace Zumbikea