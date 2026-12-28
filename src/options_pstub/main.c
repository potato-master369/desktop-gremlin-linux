// options-pstub is basically there to make
// pkg.c not a massive polkit soup

// run me as root!
#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../defines.h"

#define FALSE 0
#define TRUE 1

static int pkg_world_add(const char *pkgname) {
  char **lines = NULL;
  int n_lines = 0;
  _Bool already_installed = FALSE;
  FILE *f = fopen(DEGRLI_PKG_WORLD_PATH, "r");
  if (f != NULL) {
    char *line = NULL;
    size_t len = 0;
    while (getline(&line, &len, f) != -1) {
      line[strcspn(line, "\r\n")] = '\0';
      if (line[0] == '\0')
        continue;
      if (strcmp(line, pkgname) == 0) {
        already_installed = TRUE;
        continue;
      }

      char **tmp = realloc(lines, (n_lines + 1) * sizeof(lines[0]));
      if (tmp == NULL) {
        fprintf(stderr, "pkg: realloc failed while updating world file\n");
        free(line);
        for (int i = 0; i < n_lines; ++i)
          free(lines[i]);
        free(lines);
        fclose(f);
        return -1;
      }
      lines = tmp;
      lines[n_lines++] = strdup(line);
    }
    free(line);
    fclose(f);
  }

  if (already_installed) {
    for (int i = 0; i < n_lines; ++i)
      free(lines[i]);
    free(lines);
    return 0;
  }

  f = fopen(DEGRLI_PKG_WORLD_PATH, "w");
  if (f == NULL) {
    fprintf(stderr,
            "pkg: could not write world file " DEGRLI_PKG_WORLD_PATH ": %s\n",
            strerror(errno));
    for (int i = 0; i < n_lines; ++i)
      free(lines[i]);
    free(lines);
    return -1;
  }

  for (int i = 0; i < n_lines; ++i)
    if (fprintf(f, "%s\n", lines[i]) < 0) {
      fclose(f);
      fprintf(stderr, "pkg: write fail\n");
      return 1;
    }
  if (fprintf(f, "%s\n", pkgname) < 0) {
    fclose(f);
    fprintf(stderr, "pkg: write fail\n");
    return 1;
  }
  fclose(f);

  for (int i = 0; i < n_lines; ++i)
    free(lines[i]);
  free(lines);
  return 0;
}

static int pkg_world_remove(const char *pkgname) {
    FILE *worldfile, *tmp_file;

    char tmppath[] =
        "/usr/share/desktop-gremlin-linux/dlpm/world.XXXXXX";

    int tfd = mkstemp(tmppath);
    if (tfd == -1) {
        fprintf(stderr, "pkg: could not create tmp file: %s\n",
                strerror(errno));
        return -1;
    }

    worldfile = fopen(DEGRLI_PKG_WORLD_PATH, "r");
    if (worldfile == NULL) {
        int err = errno;
        close(tfd);
        unlink(tmppath);
        fprintf(stderr, "pkg: could not read world file: %s\n",
                strerror(err));
        return -1;
    }

    tmp_file = fdopen(tfd, "w");
    if (tmp_file == NULL) {
        int err = errno;
        fclose(worldfile);
        close(tfd);
        unlink(tmppath);
        fprintf(stderr, "pkg: could not open tmp file: %s\n",
                strerror(err));
        return -1;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, worldfile)) != -1) {
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, pkgname) != 0) {
            fprintf(tmp_file, "%s\n", line);
        }
    }

    free(line);

    if (ferror(worldfile) || ferror(tmp_file)) {
        fprintf(stderr, "pkg: error processing world file\n");
        fclose(worldfile);
        fclose(tmp_file);
        unlink(tmppath);
        return -1;
    }

    fclose(worldfile);

    if (fflush(tmp_file) != 0 || fsync(fileno(tmp_file)) != 0) {
        fprintf(stderr, "pkg: could not flush temporary file: %s\n",
                strerror(errno));
        fclose(tmp_file);
        unlink(tmppath);
        return -1;
    }

    if (fchmod(fileno(tmp_file), 0644) != 0) {
        fprintf(stderr, "pkg: could not set permissions: %s\n",
                strerror(errno));
        fclose(tmp_file);
        unlink(tmppath);
        return -1;
    }

    if (fclose(tmp_file) != 0) {
        fprintf(stderr, "pkg: could not close temporary file: %s\n",
                strerror(errno));
        unlink(tmppath);
        return -1;
    }

    if (rename(tmppath, DEGRLI_PKG_WORLD_PATH) != 0) {
        fprintf(stderr, "pkg: could not replace world file: %s\n",
                strerror(errno));
        unlink(tmppath);
        return -1;
    }

    return 0;
}

int main(int argc, char **argv) {
  if (argc != 3) {
  asofpihafsohoasfhosaf:
    fprintf(stderr,
            "Invalid usage. This program should not be run by the user.\n");
    return 1;
  }
#define MATCH(a, b) (strcmp(a, b) == 0)
  if MATCH (argv[1], "add") {
    return pkg_world_add(argv[2]);
  }
  if MATCH (argv[1], "remove") {
    return pkg_world_remove(argv[2]);
  }

  goto asofpihafsohoasfhosaf;
}
