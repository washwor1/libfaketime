#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>

#include "../src/faketime_common.h"

static int failures = 0;

static void check_offset(const char *name, const char *field, size_t actual, size_t expected)
{
  if (actual != expected)
  {
    fprintf(stderr, "FAIL: offsetof(%s, %s) = %zu, expected %zu\n",
            name, field, actual, expected);
    failures++;
  }
  else
  {
    printf("OK: offsetof(%s, %s) = %zu\n", name, field, actual);
  }
}

static void check_size(const char *name, size_t actual, size_t expected)
{
  if (actual != expected)
  {
    fprintf(stderr, "FAIL: sizeof(%s) = %zu, expected %zu\n",
            name, actual, expected);
    failures++;
  }
  else
  {
    printf("OK: sizeof(%s) = %zu\n", name, actual);
  }
}

int main()
{
  /* ft_shared_time_s must be exactly 16 bytes: two int64_t */
  check_size("ft_shared_time_s", sizeof(struct ft_shared_time_s), 16);

  /* Field offsets in ft_shared_s */
  check_offset("ft_shared_s", "ticks", offsetof(struct ft_shared_s, ticks), 0);
  check_offset("ft_shared_s", "file_idx", offsetof(struct ft_shared_s, file_idx), 8);
  check_offset("ft_shared_s", "start_time_real", offsetof(struct ft_shared_s, start_time_real), 16);
  check_offset("ft_shared_s", "start_time_mon", offsetof(struct ft_shared_s, start_time_mon), 32);
  check_offset("ft_shared_s", "start_time_mon_raw", offsetof(struct ft_shared_s, start_time_mon_raw), 48);
#ifdef CLOCK_BOOTTIME
  check_offset("ft_shared_s", "start_time_boot", offsetof(struct ft_shared_s, start_time_boot), 64);
  check_size("ft_shared_s", sizeof(struct ft_shared_s), 80);
#else
  check_size("ft_shared_s", sizeof(struct ft_shared_s), 64);
#endif

  /* mmap timestamp control page layout is an external writer/reader ABI. */
  check_offset("ft_mmap_timestamp_s", "magic", offsetof(struct ft_mmap_timestamp_s, magic), 0);
  check_offset("ft_mmap_timestamp_s", "version", offsetof(struct ft_mmap_timestamp_s, version), 8);
  check_offset("ft_mmap_timestamp_s", "size", offsetof(struct ft_mmap_timestamp_s, size), 12);
  check_offset("ft_mmap_timestamp_s", "sequence", offsetof(struct ft_mmap_timestamp_s, sequence), 16);
  check_offset("ft_mmap_timestamp_s", "mode", offsetof(struct ft_mmap_timestamp_s, mode), 24);
  check_offset("ft_mmap_timestamp_s", "spec_len", offsetof(struct ft_mmap_timestamp_s, spec_len), 28);
  check_offset("ft_mmap_timestamp_s", "offset_sec", offsetof(struct ft_mmap_timestamp_s, offset_sec), 32);
  check_offset("ft_mmap_timestamp_s", "offset_nsec", offsetof(struct ft_mmap_timestamp_s, offset_nsec), 40);
  check_offset("ft_mmap_timestamp_s", "spec", offsetof(struct ft_mmap_timestamp_s, spec), 48);
  check_size("ft_mmap_timestamp_s", sizeof(struct ft_mmap_timestamp_s), 304);

  if (failures > 0)
  {
    fprintf(stderr, "%d layout check(s) failed\n", failures);
    return EXIT_FAILURE;
  }

  printf("All layout checks passed\n");
  return EXIT_SUCCESS;
}
