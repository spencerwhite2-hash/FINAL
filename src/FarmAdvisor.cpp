#include "FarmAdvisor.h"

string FarmAdvisor::generateRecommendation(const FarmDataManager& data) const {
    if (data.getRecordCount() == 0) {
        return "No recommendation available because no data has been loaded.";
    }

    string bestSeason = data.getMostProfitableSeason();
    string bestSource = data.getBestRevenueSource();
    double totalProfit = data.getTotalProfit();

    if (totalProfit < 0) {
        return "Recommendation: The farm is losing money overall. Reduce expenses and focus on the stronger revenue source: " + bestSource + ".";
    }

    return "Recommendation: Prioritize " + bestSource +
        " and prepare heavily for " + bestSeason +
        " because " + bestSeason +
        " is the most profitable season overall and " + bestSource +
        " is the strongest revenue source overall.";
}