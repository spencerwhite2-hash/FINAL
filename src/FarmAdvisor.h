#ifndef FARMADVISOR_H
#define FARMADVISOR_H

#include <string>
#include "FarmDataManager.h"
using namespace std;

class FarmAdvisor {
public:
	string generateRecommendation(const FarmDataManager& data) const; // Generate a recommendation based on the farm data
};

#endif