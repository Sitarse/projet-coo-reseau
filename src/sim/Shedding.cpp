#include "pg/sim/Shedding.hpp"

namespace pg {

    Power PriorityShedding::apply(Grid& grid, Power missing_power) const {
        if (missing_power <= Power(0.0)) {
            return Power(0.0);
        }

        DynamicArray<Consumer*> list = grid.get_consumers();
        int n = list.get_size();

        // Sort consumers by decreasing priority, then by file order
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                bool higher_priority = list[j]->get_priority() > list[i]->get_priority();
                bool same_priority_earlier = list[j]->get_priority() == list[i]->get_priority()
                                             && list[j]->get_file_order() < list[i]->get_file_order();

                if (higher_priority || same_priority_earlier) {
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
