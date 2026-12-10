#pragma once

#include "zumbikea/math/runtime_values.hpp"

namespace Zumbikea {
	namespace Entities {
		class Life : public Math::RuntimeLimitedValue<Life, float> {
			public:


				Life(float value, float max)
					: Math::RuntimeLimitedValue<Life, float>(value, max) {}
		};
	} // namespace Entities
} // namespace Zumbikea