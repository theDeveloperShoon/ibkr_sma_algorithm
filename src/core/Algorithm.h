#pragma once
#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "MarketTick.hpp"
#include "State.h"

class Algorithm {
 public:
	virtual ~Algorithm() = default;

	virtual STATE update(const MarketTick& tick) = 0;
	virtual STATE getState() const = 0;
	virtual void reset() = 0;
};

#endif  // !ALGORITHM_H
