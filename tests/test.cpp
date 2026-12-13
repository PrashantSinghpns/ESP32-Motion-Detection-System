#include <cassert>
#include "../include/motion.h"

int main() {
    Alert a;
    assert(!a.update(0, false));
    assert(a.update(0, true));
    assert(a.update(4999, false));
    assert(!a.update(5000, false));
    assert(a.update(6000, true));
    assert(a.update(10999, true));
    assert(a.update(11000, false));
    assert(!a.update(15999, false));
    assert(a.update(UINT32_MAX - 100, true));
    assert(a.update(4898, false));
    assert(!a.update(4899, false));
}
