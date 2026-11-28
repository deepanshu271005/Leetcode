 

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        long long remBudget = budget;
        long long minPrice = items[0][1];
        int maxFactor = 0;

        for (const auto& item : items) {
            minPrice = min(minPrice, static_cast<long long>(item[1]));
            maxFactor = max(maxFactor, item[0]);
        }

        // Count occurrences of each factor and then multiples of each factor
        vector<long long> multCount(maxFactor + 1, 0);
        for (const auto& item : items) {
            multCount[item[0]]++;
        }

        for (int d = 1; d <= maxFactor; ++d) {
            for (int m = 2 * d; m <= maxFactor; m += d) {
                multCount[d] += multCount[m];
            }
        }

        // Group boosted ("2-for-1-purchase") slots by price in ascending order
        map<long long, long long> boostedByPrice;
        for (const auto& item : items) {
            int f = item[0];
            long long price = item[1];
            long long gain = multCount[f] - 1; // exclude self (i != j)

            if (gain > 0 && price <= 2 * minPrice) {
                boostedByPrice[price] += gain;
            }
        }

        long long totalItems = 0;
        for (const auto& [price, availableSlots] : boostedByPrice) {
            if (remBudget < price) break;
            long long take = min(availableSlots, remBudget / price);
            totalItems += 2 * take;
            remBudget -= take * price;
        }

        // Spend remaining budget on the cheapest item (1 item per purchase)
        totalItems += remBudget / minPrice;

        return static_cast<int>(totalItems);
    }
};