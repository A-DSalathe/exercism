#include "power_of_troy.h"

namespace troy {

void give_new_artifact(human& h, std::string artifact_name) {
    h.possession = std::make_unique<artifact>(artifact_name);
}

void exchange_artifacts(std::unique_ptr<artifact>& a1, std::unique_ptr<artifact>& a2) {
    std::swap(a1, a2);
}

void manifest_power(human& h, std::string power_effect) {
    h.own_power = std::make_shared<power>(power_effect);
}

void use_power(human& h1, human& h2) {
    h2.influenced_by = h1.own_power;
}

int power_intensity(const human& h) {
    int intensity = 0;
    if (h.own_power != nullptr) {
        intensity = static_cast<int>(h.own_power.use_count());
    }
    return intensity;
}  // namespace troy


}  // namespace troy

