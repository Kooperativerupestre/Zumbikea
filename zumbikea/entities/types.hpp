#pragma once

#include "zumbikea/math/runtime_values.hpp"

namespace Zumbikea {
	namespace Entities {
		class Life : public Math::RuntimeLimitedValue<Life, float> {
			public:

				using Math::RuntimeLimitedValue<Life, float>::RuntimeLimitedValue;
		};
	} // namespace Entities
} // namespace Zumbikea