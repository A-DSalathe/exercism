#include "lasagna_master.h"

namespace lasagna_master {

// TODO: add your solution here
int preparationTime(std::vector<std::string> layers, int time) {
    return layers.size() * time;
}

amount quantities(std::vector<std::string> layers) {
    amount result{0, 0.0};
    for (const auto& layer : layers) {
        if (layer == "noodles") {
            result.noodles += 50;
        } else if (layer == "sauce") {
            result.sauce += 0.2;
        }
    }
    return result;
}

void addSecretIngredient(std::vector<std::string>& myList, const std::vector<std::string>& friendsList) {
    if (!friendsList.empty()) {
        myList.back() = friendsList.back();
    }
}

void addSecretIngredient(std::vector<std::string>& myList, const std::string& friendsSecret) {
    if (!friendsSecret.empty()) {
        myList.back() = friendsSecret;
    }
}

std::vector<double> scaleRecipe(const std::vector<double>& recipe, int portions) {
    std::vector<double> scaled(recipe.size());
    double scaleFactor = static_cast<double>(portions) / 2.0; 
    for (size_t i = 0; i < recipe.size(); ++i) {
        scaled[i] = recipe[i] * scaleFactor;
    }
    return scaled;
}

}  // namespace lasagna_master
