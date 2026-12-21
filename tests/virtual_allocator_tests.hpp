#include "vfs/virtual_allocator.hpp"

#if VFS_PLATFORM_POSIX
#   include <sys/mman.h>
#endif

namespace virtual_allocator_tests {

    constexpr auto page_size     = 0x1000;
    constexpr auto reserved_size = 16 * page_size;

    // Whether the page at the address belongs to a reservation.
    inline bool is_reserved(void *pAddr)
    {
#if VFS_PLATFORM_WIN
        auto info = MEMORY_BASIC_INFORMATION{};
        return VirtualQuery(pAddr, &info, sizeof(info)) != 0 && info.State != MEM_FREE;
#elif VFS_PLATFORM_POSIX
        return msync(pAddr, page_size, MS_ASYNC) == 0;
#endif
    }

} /*virtual_allocator_tests*/

TEST_CASE("Virtual allocator.", "[virtualallocator]")
{
    using namespace virtual_allocator_tests;

    auto pAddr = static_cast<uint8_t*>(vfs::virtual_allocator::reserve(reserved_size));
    REQUIRE(pAddr != nullptr);
    REQUIRE(is_reserved(pAddr));

    SECTION("committed memory can be written and read")
    {
        REQUIRE(vfs::virtual_allocator::commit(pAddr, page_size) == pAddr);

        pAddr[0]             = 1;
        pAddr[page_size - 1] = 2;
        REQUIRE(pAddr[0] == 1);
        REQUIRE(pAddr[page_size - 1] == 2);

        REQUIRE(vfs::virtual_allocator::deallocate(pAddr, reserved_size));
    }

    SECTION("deallocating gives the whole reservation back")
    {
        REQUIRE(vfs::virtual_allocator::commit(pAddr, page_size) == pAddr);

        REQUIRE(vfs::virtual_allocator::deallocate(pAddr, reserved_size));

        REQUIRE_FALSE(is_reserved(pAddr));
        REQUIRE_FALSE(is_reserved(pAddr + reserved_size - page_size));
    }
}
