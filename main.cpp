#include <iostream>
#include "merge2.h"

int main()
{
    int a[] = {1, 2, 2, 3};
    int b[] = {2, 4, 4, 5};
    int c[8];

    int* end = merge(a, 4, b, 4, c);

    std::cout << "Original:\n";
    for (int* p = c; p < end; ++p)
        std::cout << *p << " ";

    std::cout << "\n";

    int* res = merge_safe(a, 4, b, 4);

    std::cout << "Safe:\n";
    for (int i = 0; i < 8; ++i)
        std::cout << res[i] << " ";

    destroy_array(res, 8);

    return 0;
}
