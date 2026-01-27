//
// Created by roteklaue on 1/27/26.
//

#ifndef CONF_H
#define CONF_H
#include <stddef.h>

  void ensure_config();

  const char* get_conf_file_path(char *buffer, size_t size);
  bool conf_get_option(const char *key, char *value, size_t size);
  bool conf_set_option(const char *key, const char *value);
  void ensure_theme_dir();

  int list_themes(char themes[][256], int max_themes);

#endif //CONF_H
