#include "CustomProject.h"
#include <stdexcept>

namespace miit::construction {

CustomProject::CustomProject(const std::string& name, const int basePrice, const int markup)
    : Project(name, basePrice), markup_(markup) {
    if (markup <= 0) {
        throw std::invalid_argument("Наценка должна быть положительной");
    }
}

long long CustomProject::getPrice() const noexcept {
    // Один процент от рубля равен одной копейке.
    return static_cast<long long>(basePrice_) * (static_cast<long long>(kopecksPerRuble) + markup_);
}

}
