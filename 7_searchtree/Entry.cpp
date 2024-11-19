#include "../lib/print.h"

int main() {
    Entry<int, std::string> e1(33, "test");  // Uses default int and default string
    std::cout << "e1.key = " << e1.key << ", e1.value = " << e1.value << endl;

    Entry<int, std::string> e2(42, "Hello");
    std::cout << "e2.key = " << e2.key << ", e2.value = '" << e2.value << "'\n";

    return 0;
}
