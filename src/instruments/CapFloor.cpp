#include "fixedincome/instruments/CapFloor.h"
#include "fixedincome/pricing/CapletFloorletPricer.h"
#include "fixedincome/instruments/CapFloor.h"
#include <vector>
#include <stdexcept>

namespace fixedincome
{
	CapFloor::CapFloor(
		const std::vector<CapletFloorlet>& periods)
		: periods_(periods)
	{
		if (periods_.empty())
		{
			throw std::invalid_argument(
				"Periods cannot be empty.");
		}

		for (std::size_t i = 0; i + 1 < periods_.size(); ++i)
		{
			const auto& A = periods_[i];
			const auto& B = periods_[i + 1];
			if (A.type() != B.type())
			{
				throw std::invalid_argument(
					"All periods must have the same OptionType.");
			}

			if (A.endTime() > B.startTime())
			{
				throw std::invalid_argument(
					"Time period overlapped.");
			}
		}

	}

	const std::vector<CapletFloorlet>& CapFloor::periods() const
	{
		return periods_;
	}
}