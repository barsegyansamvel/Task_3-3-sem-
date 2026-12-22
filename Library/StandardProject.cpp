#include "StandardProject.h"

namespace miit::construction {

long long StandardProject::getPrice() const noexcept {
    return static_cast<long long>(basePrice_) * kopecksPerRuble;
}

}
