#ifndef TABLES__TABEL_ERROR
#define TABLES__TABEL_ERROR


#include <cstdint>

namespace tables{
enum class table_error : std::uint8_t
{
    KEY_ALREADY_EXISTS,
    TABEL_EXISTS,
    TABLE_NOT_FOUND
};
}
#endif
