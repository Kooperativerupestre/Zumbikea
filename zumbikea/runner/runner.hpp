#pragma once
#include <cstddef>
#include <zumbikea/world/world.hpp>

namespace Zumbikea {
	namespace Runner {

		class Runner {
			private:


				std::unique_ptr<World::World> world_;
				std::size_t                   time = 0;

			public:

				Runner(World::World &&world)
					: world_(std::make_unique<World::World>(std::move(world))) {}

				void run();

				const World::World &get() const {
					return *world_;
				}
		};
	} // namespace Runner
} // namespace Zumbikea