#include "cmd.hpp"
#include "usbd_cdc_if.hpp"
#include <string>

#define CMD_BUF_SIZE 256U

static uint8_t cmd_buf[CMD_BUF_SIZE];
static uint32_t cmd_buf_curr_idx = 0;

static void cmd_newline();
static void cmd_handle_command();


void cmd_init() {
  cmd_newline();
}

void cmd_process(uint8_t *buf, uint32_t len) {
  for (uint32_t i = 0; i < len; ++i) {
    switch (buf[i]) {
    case '\n':
      cmd_buf[cmd_buf_curr_idx] = 0;
      ++cmd_buf_curr_idx;
      cmd_handle_command();
      cmd_buf_curr_idx = 0;
      break;
    case '\r':
      break;
    default:
      cmd_buf[cmd_buf_curr_idx] = buf[i];
      ++cmd_buf_curr_idx;
      break;
    }
  }
}

static void cmd_handle_command() {
  static std::string response;
  if (std::string(reinterpret_cast<const char *>(cmd_buf)) == "temp") {
    response = "temp: 0C\r\n";
  } else {
    response = "Supported commands: temp\r\n";
  }
  CDC_Write_FS((uint8_t *)response.c_str(), response.size());
  cmd_newline();
}

static void cmd_newline() {
  static std::string response = "root@stm32: ";
  CDC_Write_FS((uint8_t *)response.c_str(), response.size());
}