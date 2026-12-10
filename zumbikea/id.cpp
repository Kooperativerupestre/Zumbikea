#include "zumbikea/random.hpp"

#include <zumbikea/id.hpp>

namespace Zumbikea {
	Core::Id Core::gen_id() {
		return Random::gen<Id>();
	}
} // namespace Zumbikea