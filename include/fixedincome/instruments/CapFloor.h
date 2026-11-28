#pragma once
#include "fixedincome/instruments/CapletFloorlet.h"
#include <vector>

namespace fixedincome
{
	class CapFloor
	{
	public:
		explicit CapFloor(
			const std::vector<CapletFloorlet>& periods);

		const std::vector<CapletFloorlet>& periods() const;

	private:
		std::vector<CapletFloorlet> periods_;
	};
}