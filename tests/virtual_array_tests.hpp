#include "vfs/virtual_array.hpp"

namespace virtual_array_tests {

    // 24 bytes do not divide a page: the array's last page is only partly used.
    struct element
    {
        uint64_t a;
        uint64_t b;
        uint64_t c;
    };
    static_assert(4096 % sizeof(element) != 0);

    constexpr auto max_element_count = 100'000u;

} /*virtual_array_tests*/

TEST_CASE("Virtual array.", "[virtualarray]")
{
    using namespace virtual_array_tests;

    SECTION("it holds its maximum element count")
    {
        auto upArray = std::make_unique<vfs::virtual_array<element, max_element_count>>();
        auto &array  = *upArray;

        for (auto i = 0u; i < max_element_count; ++i)
        {
            const auto index = array.emplace(element{ i, i + 1ull, i + 2ull });
            REQUIRE(index == i);
        }

        REQUIRE(array.size() == max_element_count);

        auto isIntact = true;
        for (auto i = 0u; i < max_element_count; ++i)
        {
            isIntact = isIntact && array.isIndexValid(i) && array[i].a == i && array[i].b == i + 1ull && array[i].c == i + 2ull;
        }
        REQUIRE(isIntact);
    }
}
