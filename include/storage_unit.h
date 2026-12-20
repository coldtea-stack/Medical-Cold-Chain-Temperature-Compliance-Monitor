#ifndef STORAGE_UNIT_H
#define STORAGE_UNIT_H

#include "common.h"

Status_t add_storage_unit(StorageUnit_t units[],
                          size_t *unit_count,
                          const StorageUnit_t *new_unit);

int find_storage_unit_by_id(const StorageUnit_t units[],
                            size_t unit_count,
                            const char *storage_id);

#endif
