#include "communication.hpp"
#include "clock.hpp"
#include "mode.hpp"
#include "usbd_cdc_if.h"
#include "utils.hpp"
#include "version.hpp"

#include "etl/string_utilities.h"
#include "etl/to_arithmetic.h"

extern uint32_t _reboot_cookie;
extern USBD_HandleTypeDef hUsbDeviceFS;

Communication::output_t Communication::cout;
int Communication::Command::argc = 0;
etl::array<etl::string<Communication::Command::STRING_LENGTH>, 6> Communication::Command::argv;
etl::unordered_map<etl::string_view, etl::delegate<void(void)>, Communication::Command::MAP_LENGTH> Communication::Command::command_map;


extern "C" {
int _write(int file, char* data, int len)
{
    (void)file;
    /* ヌル終端をつけるための処理 */
    const uint16_t str_size = 256;
    const uint16_t len_limited = len < str_size ? len : str_size;
    char str[str_size + 1];
    memcpy(str, data, len_limited);
    str[len_limited] = '\0';
    /* 文字列が切り捨てられた場合は改行する. */
    Communication::cout << str << (len > str_size ? Communication::endl : Communication::flush);
    return len;
}
}

namespace Communication
{

namespace Command
{
static bool change_variable_flag = false;
static etl::string<STRING_LENGTH> variable_to_change;

/**
 * @brief argが正しい場合、値を変更しtrueを返す.
 *        その他の場合は設定されている値をcoutしてfalseを返す. その際、次に数字だけ入力すると変更できる.
 *
 */
template <typename T>
bool changeVariable(T& variable, bool change_next_time = false)
{
    if (argv.at(1).length() == 0) {
        cout << argv.at(0) << " is \"" << variable << "\"" << endl;
        change_variable_flag = change_next_time;
        variable_to_change = argv.at(0);
        return false;
    }
    auto parsed_value = stof(argv.at(1));
    if (parsed_value.has_value()) {
        variable = parsed_value.value();
        cout << argv.at(0) << " is set to \"" << variable << "\"" << endl;
        return true;
    }
    return false;
}

void checkNumericCommand()
{
    if (change_variable_flag && stof(argv.at(0)).has_value()) {
        argv.at(1) = argv.at(0);
        argv.at(0) = variable_to_change;
    }
    change_variable_flag = false;
}

/**
 * @brief settingcoutコマンドで使用する関数
 */
template <typename T>
void settingCout(T& val, etl::string_view view)
{
    cout << hex << showbase << &val << " " << view << ": ";
    cout << dec << noshowbase << val << endl;
}

void init()
{
    /**************
         flash
    ***************/
    /* 設定を保存 */
    command_map["save"] = []() {
        cout << "Saving..." << endl;
        // if (setting.saveFlash()) {
        // cout << "Saved!" << endl;
        // } else {
        // cout << "Failed to save." << endl;
        // }
    };
    /* 設定を初期化 */
    command_map["reset"] = []() {
        // setting.resetFlash();
        cout << "All settings have been reset and saved." << endl;
    };

#define p(f) settingCout(setting.flash.f, #f)
    /* 設定値をcoutする */
    command_map["settingcout"] = []() {
        // p(ERROR_CODE);
        // p(FLASH_TERMINATION);
    };
#undef p

    command_map["sensordebug"] = []() {
        mode.setDebugMode(Mode::DebugMode::SENSOR);
    };
    /**************
     System control
    ***************/
    /* 再起動 */
    command_map["reboot"] = []() {
        ScopedLock lock;
        delay_ms(5);  // coutを待つため
        cout << "reboot" << endl;
        delay_ms(100);
        HAL_NVIC_SystemReset();
    };
    /* dfuモードに入る */
    command_map["dfu"] = []() {
        ScopedLock lock;
        _reboot_cookie = 0xDEADBEEF;
        delay_ms(100);
        HAL_NVIC_SystemReset();
    };
    command_map["deviceinfo"] = []() {
        cout << "Circuit Lecture 2025" << endl;
        cout << "Build time: " __DATE__ " - " __TIME__ << endl;
        cout << "Firmware version: " << GIT_HASH_BOARD << endl;
        cout << endl;
    };
}

/**
 * @brief usb_cdcから受け取ったcharをargvに分解する
 */
void split(uint8_t* data, uint32_t len)
{
    etl::string<STRING_LENGTH> str;

    // 改行コードを削除
    if (data[len - 1] == '\n') {
        len--;
    }
    if (data[len - 1] == '\r') {
        len--;
    }

    str.assign(reinterpret_cast<char*>(data), len);
    for (auto& arg : argv) {
        arg.clear();
    }
    argc = 0;

    etl::optional<etl::string_view> token;
    token.value() = "";
    while ((token = etl::get_token(str, " ", token, true))) {
        if (argc == static_cast<int>(argv.size())) {
            cout << "Over capacity of argv(<=" << argv.size() << ")" << endl;
            return;
        }
        argv.at(argc).assign(token.value().begin(), token.value().end());
        argc++;
    }
}


/**
 * @brief strをfloatに変換する関数. 例外時にnulloptを返す
 */
etl::optional<float> stof(const etl::string_view& str)
{
    etl::to_arithmetic_result result = etl::to_arithmetic<float>(str);
    if (result.has_value()) {
        return result.value();
    } else {
        return etl::nullopt;
    }
}
}  // namespace Command


/**
 * @brief update関数. 送受信, 各種コマンドの実行を行う.
 *
 */
void update()
{
    if (receive()) {
        // 入力許可状態かどうかを判定
        if (Command::argv.at(0) == "") {
            cout << endl;
            mode.setDebugMode(Mode::DebugMode::NONE);
        } else {
            Command::checkNumericCommand();
            if (Command::command_map.count(Command::argv[0]) == 0) {
                cout << "No command found with name \"" << (const char*)Command::argv.at(0).data() << "\"" << endl;
            } else {
                Command::command_map[Command::argv.at(0)]();
            }
        }
    }

    send();
}

/**
 * @brief USB CDCでデータを受信する
 *
 */
bool receive()
{
    USBD_CDC_HandleTypeDef* hcdc = (USBD_CDC_HandleTypeDef*)hUsbDeviceFS.pClassData;
    if (hcdc == nullptr) {
        // USBの初期化は割り込みで行われる(HAL_PCD_SetupStageCallback)ので待つ
        return false;
    }

    if (hcdc->RxLength != 0) {
        // 入力データを分解
        Command::split(hcdc->RxBuffer, hcdc->RxLength);
        hcdc->RxLength = 0;
        return true;
    }
    return false;
}

/**
 * @brief USB CDCでデータを送信する. ダブルバッファリングにすれば、settingcoutもdelayする必要なくなる
 *
 */
void send()
{
    if (cout.tx_flag_ || cout.tx_str_[cout.tx_index_].is_truncated()) {
        if (CDC_Transmit_FS((uint8_t*)cout.tx_str_[cout.tx_index_].c_str(), cout.tx_str_[cout.tx_index_].length()) != USBD_BUSY) {
            cout.tx_index_ ^= 1;
            cout.tx_str_[cout.tx_index_].clear();
            cout.tx_flag_ = false;
        }
    }
}

void output_t::flush()
{
    show_base_flag_ = false;
    base_ = 10;
    tx_flag_ = true;
    send();
}
void output_t::setBase(uint8_t base)
{
    base_ = base;
}
void output_t::showBase(bool show_base)
{
    show_base_flag_ = show_base;
}

/**
 * @brief Communication::cout << hoge << fuga << Communication::endl; で文字列を送信する.
 *
 * @return output_t&
 */
output_t& output_t::operator<<(char* str)
{
    tx_str_[tx_index_] += str;
    return *this;
}
output_t& output_t::operator<<(const char* str)
{
    tx_str_[tx_index_] += str;
    return *this;
}
output_t& output_t::operator<<(void* ptr)
{
    etl::to_string(ptr, tx_str_[tx_index_], etl::format_spec().base(base_).show_base(show_base_flag_), true);
    return *this;
}
output_t& output_t::operator<<(bool val)
{
    etl::to_string(val, tx_str_[tx_index_], etl::format_spec().boolalpha(true), true);
    return *this;
}
output_t& output_t::operator<<(float val)
{
    etl::to_string(val, tx_str_[tx_index_], etl::format_spec().precision(6), true);
    return *this;
}
output_t& output_t::operator<<(const etl::string_view& str)
{
    tx_str_[tx_index_] += str.data();
    return *this;
}
output_t& output_t::operator<<(output_t& (*pf)(output_t&))
{
    return pf(*this);
}

/**
 * @brief 所謂マニピュレータとされているもの
 *
 * @param cout_
 * @return output_t&
 */
output_t& endl(output_t& cout_)
{
    cout_ << "\n";
    cout_.flush();
    return cout_;
}
output_t& flush(output_t& cout_)
{
    cout_.flush();
    return cout_;
}
output_t& hex(output_t& cout_)
{
    cout_.setBase(16);
    return cout_;
}
output_t& dec(output_t& cout_)
{
    cout_.setBase(10);
    return cout_;
}
output_t& bin(output_t& cout_)
{
    cout_.setBase(2);
    return cout_;
}
output_t& showbase(output_t& cout_)
{
    cout_.showBase(true);
    return cout_;
}
output_t& noshowbase(output_t& cout_)
{
    cout_.showBase(false);
    return cout_;
}
}  // namespace Communication

extern "C" {
extern PCD_HandleTypeDef hpcd_USB_OTG_FS;

void OTG_FS_IRQHandler(void)
{
    HAL_PCD_IRQHandler(&hpcd_USB_OTG_FS);
}
}
