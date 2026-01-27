//
// Created by roteklaue on 1/27/26.
//

#include "conf.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>
#include <string.h>
#include <ctype.h>

static void to_lower(char *str) {
    if (!str) return;
    for (size_t i = 0; str[i]; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

const char* get_home_dir() {
    const char *home = getenv("HOME");
    if (!home) {
        const struct passwd *pw = getpwuid(getuid());
        if (pw) home = pw->pw_dir;
        else home = ".";
    }
    return home;
}

const char* get_conf_file_path(char *buffer, size_t size) {
    snprintf(buffer, size, "%s/.config/powerctl-menu/powerctl.conf", get_home_dir());
    return buffer;
}

void ensure_config() {
    const char *home = get_home_dir();

    char config_dir[512];
    snprintf(config_dir, sizeof(config_dir), "%s/.config/powerctl-menu", home);
    mkdir(config_dir, 0755);

    ensure_theme_dir();

    char conf_file[512];
    get_conf_file_path(conf_file, sizeof(conf_file));
    if (access(conf_file, F_OK) != 0) {
        FILE *f = fopen(conf_file, "w");
        if (f) {
            fprintf(f, "# shutdown config\n");
            fprintf(f, "logout=hyprctl dispatch exit\n");
            fprintf(f, "restart=systemctl reboot\n");
            fprintf(f, "shutdown=systemctl poweroff\n");
            fprintf(f, "# theme= # theme location\n");
            fclose(f);
        }
    }
}

void ensure_theme_dir() {
    char theme_dir[512];
    snprintf(theme_dir, sizeof(theme_dir), "%s/.config/powerctl-menu/theme", get_home_dir());
    mkdir(theme_dir, 0755);
}

bool conf_get_option(const char *key, char *value, size_t size) {
    if (!key || !value) return false;

    char conf_file[512];
    get_conf_file_path(conf_file, sizeof(conf_file));

    FILE *f = fopen(conf_file, "r");
    if (!f) return false;

    char line[512];
    bool found = false;
    char key_lower[256];
    strncpy(key_lower, key, sizeof(key_lower));
    key_lower[255] = '\0';
    to_lower(key_lower);

    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || strlen(line) < 3) continue;

        char k[256], v[256];
        if (sscanf(line, "%255[^=]=%255[^\n]", k, v) == 2) {
            char k_lower[256];
            strncpy(k_lower, k, sizeof(k_lower));
            k_lower[255] = '\0';
            to_lower(k_lower);

            if (strcmp(k_lower, key_lower) == 0) {
                strncpy(value, v, size);
                value[size - 1] = '\0';
                found = true;
                break;
            }
        }
    }

    fclose(f);
    return found;
}

bool conf_set_option(const char *key, const char *value) {
    char conf_file[512];
    get_conf_file_path(conf_file, sizeof(conf_file));

    FILE *f = fopen(conf_file, "r");
    if (!f) return false;

    char tmp_file[512];
    snprintf(tmp_file, sizeof(tmp_file), "%s.tmp", conf_file);
    FILE *out = fopen(tmp_file, "w");
    if (!out) {
        fclose(f);
        return false;
    }

    char line[512];
    bool updated = false;
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || strlen(line) < 3) {
            fputs(line, out);
            continue;
        }
        char k[256], v[256];
        if (sscanf(line, "%255[^=]=%255[^\n]", k, v) == 2) {
            if (strcmp(k, key) == 0) {
                fprintf(out, "%s=%s\n", key, value);
                updated = true;
            } else {
                fputs(line, out);
            }
        } else {
            fputs(line, out);
        }
    }

    if (!updated) {
        fprintf(out, "%s=%s\n", key, value);
    }

    fclose(f);
    fclose(out);

    rename(tmp_file, conf_file);
    return true;
}

int list_themes(char themes[][256], int max_themes) {
    char theme_dir[512];
    snprintf(theme_dir, sizeof(theme_dir), "%s/.config/powerctl-menu/theme", get_home_dir());

    int count = 0;
    FILE *fp = popen("ls -1 ~/.config/powerctl-menu/theme 2>/dev/null", "r");
    if (!fp) return 0;

    char line[256];
    while (fgets(line, sizeof(line), fp) && count < max_themes) {
        line[strcspn(line, "\n")] = '\0';
        strncpy(themes[count], line, 255);
        themes[count][255] = '\0';
        count++;
    }

    pclose(fp);
    return count;
}
