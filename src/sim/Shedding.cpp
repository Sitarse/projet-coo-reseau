#include "pg/sim/Shedding.hpp"

namespace pg {

    Power PriorityShedding::apply(Grid& grid, Power missing_power) const {
        DynamicArray<Consumer*> list = grid.get_consumers();
        int n = list.get_size();

        // Sort consumers by decreasing priority
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (list[j]->get_priority() > list[i]->get_priority()) {
                    Consumer* temp = list[i];
                    list[i] = list[j];
                    list[j] = temp;
                }
            }
        }

        Power remaining = missing_power;
        Power total_shed(0.0);

        for (int i = 0; i < n; i++) {
            Power demand = list[i]->get_demand();
            Power cut = demand;

            if (remaining < cut) {
                cut = remaining;
            }

            list[i]->set_shed_power(cut);
            remaining -= cut;
            total_shed += cut;
        }

        return total_shed;
    }
}
