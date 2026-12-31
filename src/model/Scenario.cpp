#include "pg/model/Scenario.hpp"

namespace pg {
    
    void Scenario::add_step(const StepContext& step) {
        steps.add(step);
    }

    int Scenario::get_size() const {
        return steps.get_size();
    }

    bool Scenario::is_empty() const {
        return steps.is_empty();
    }

    const StepContext& Scenario::at(int index) const {
        return steps.at(index);
    }
}
