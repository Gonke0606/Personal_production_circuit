#pragma once

#include "etl/array.h"
#include "etl/delegate.h"
#include "etl/optional.h"
#include "etl/string.h"
#include "etl/string_view.h"
#include "etl/to_string.h"
#include "etl/unordered_map.h"
#include <cstdint>

// #include "ori_def.hpp"
#include "usbd_cdc_if.h"

extern uint8_t UserTxBufferFS[APP_TX_DATA_SIZE];

namespace Communication
{
// main cycle
void update();
bool receive();
void send();

/**
 * @brief Receive and parse commands from USB CDC
 *
 */
namespace Command
{
constexpr int16_t STRING_LENGTH = 32;  // USB CDCのMAX受信バッファサイズは64
constexpr int16_t MAP_LENGTH = 100;    // コマンドの最大数

extern int argc;
extern etl::array<etl::string<STRING_LENGTH>, 6> argv;

void init();

void split(uint8_t* data, uint32_t len);
etl::optional<float> stof(const etl::string_view& str);


// std::functionはヒープに関数オブジェクトを確保するので、etl::delegateを使用する
// etl::delegateは関数オブジェクトのポインタを保持するだけなので、ラムダ式のスコープを超えたキャプチャができない
extern etl::unordered_map<etl::string_view, etl::delegate<void(void)>, MAP_LENGTH> command_map;

}  // namespace Command


/**
 * @brief Transmit data to USB CDC (substitute for printf)
 *
 */
class output_t
{
private:
    etl::array<etl::string_ext, 2> tx_str_ = {etl::string_ext((char*)UserTxBufferFS, APP_TX_DATA_SIZE / 2),
        etl::string_ext((char*)(UserTxBufferFS + APP_TX_DATA_SIZE / 2), APP_TX_DATA_SIZE / 2)};
    bool tx_flag_ = false;
    uint8_t tx_index_ = 0;
    uint8_t base_ = 10;
    bool show_base_flag_ = false;

public:
    void flush();
    void showBase(bool show_base);
    void setBase(uint8_t base);

    friend void send();

    template <typename T, etl::enable_if_t<!etl::is_pointer_v<T>, std::nullptr_t> = nullptr>
    output_t& operator<<(const T& val)
    {
        if constexpr (etl::is_enum_v<T>) {
            etl::to_string(static_cast<int32_t>(val), tx_str_[tx_index_], etl::format_spec().base(base_).show_base(show_base_flag_), true);
            return *this;
        } else {
            etl::to_string(val, tx_str_[tx_index_], etl::format_spec().base(base_).show_base(show_base_flag_), true);
            return *this;
        }
    }
    template <size_t N>
    output_t& operator<<(const etl::string<N>& str)
    {
        tx_str_[tx_index_] += str;
        return *this;
    }
    output_t& operator<<(char* str);
    output_t& operator<<(const char* str);
    output_t& operator<<(void* ptr);
    output_t& operator<<(bool val);
    output_t& operator<<(float val);
    output_t& operator<<(const etl::string_view& str);
    output_t& operator<<(output_t& (*pf)(output_t&));
};

output_t& endl(output_t& cout_);
output_t& flush(output_t& cout_);
output_t& hex(output_t& cout_);
output_t& dec(output_t& cout_);
output_t& bin(output_t& cout_);
output_t& showbase(output_t& cout_);
output_t& noshowbase(output_t& cout_);

extern output_t cout;

}  // namespace Communication
