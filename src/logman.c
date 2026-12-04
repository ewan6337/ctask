#define TIME_LEN 20
#define NUM_LEN 12
#define LINE_LEN 128

#include "logman.h"
#include <stdarg.h>
#include <stdio.h>
#include <time.h>

static const char *const LOG_PATH = "log/trace_log.txt";
static const char *const APPEND = "a";
static const char *const READ = "r";

static void get_time(char *str) {
  time_t current_time = time(NULL);
  struct tm *time_info = localtime(&current_time);

  strftime(str, (size_t)TIME_LEN, "%Y-%m-%d %H:%M:%S", time_info);
}

static LogResult write_log(const int count, ...) {
  FILE *fp = fopen(LOG_PATH, APPEND);
  if (fp == NULL) {
    return LOG_OPEN_FAILED;
  }

  char ts[TIME_LEN];
  get_time(ts);
  fprintf(fp, "%s", ts);

  va_list args;
  va_start(args, count);
  for (int i = 0; i < count; i++) {
    fprintf(fp, ", %s", va_arg(args, const char *));
  }
  va_end(args);

  fputc('\n', fp);

  int write_failed = ferror(fp);

  if (fclose(fp) == EOF) {
    return LOG_CLOSE_FAILED;
  }

  return write_failed == 0 ? LOG_SUCCEEDED : LOG_PUT_FAILED;
}

LogResult log_login_attempt(void) { return write_log(1, "login attempted"); }

LogResult log_login_failure(const char *reason) {
  return write_log(2, "login failed", reason);
}

LogResult log_login_success(const char *user_id) {
  return write_log(2, "login succeeded", user_id);
}

LogResult log_admin_login(void) { return write_log(1, "admin logged in"); }

LogResult log_init_machine(void) { return write_log(1, "machine initialized"); }

LogResult log_print_state(void) { return write_log(1, "state printed"); }

LogResult log_print_log(void) { return write_log(1, "log printed"); }

void print_log(void) {
  log_print_log();

  FILE *fp = fopen(LOG_PATH, READ);
  if (fp == NULL) {
    printf("log open failed\n");
    return;
  }

  char line[LINE_LEN];
  while (fgets(line, LINE_LEN, fp) != NULL) {
    printf("%s", line);
  }

  fclose(fp);
}

LogResult log_input(const char *target, int number) {
  char num_str[NUM_LEN];
  snprintf(num_str, NUM_LEN, "%d", number);
  return write_log(3, "input", target, num_str);
}

LogResult log_output(const char *target, int number) {
  char num_str[NUM_LEN];
  snprintf(num_str, NUM_LEN, "%d", number);
  return write_log(3, "output", target, num_str);
}

LogResult log_logout(void) { return write_log(1, "logged out\n\n"); }

LogResult log_terminate(void) { return write_log(1, "process terminated\n\n"); }
