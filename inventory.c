#include "inventory.h"
#include <stdio.h>
#include <string.h>

// Returns 1 on success, 0 on failure
int add_item(const Item* item) {
    if (!item) return 0;

    // Check for duplicate ID
    Item existing;
    if (get_item(item->id, &existing) == 1) {
        return 0; // Duplicate ID rejected
    }

    FILE* f = fopen(DATA_FILE, "ab");
    if (!f) return 0;

    size_t written = fwrite(item, sizeof(Item), 1, f);
    fclose(f);
    return (written == 1) ? 1 : 0;
}

// Returns 1 on success, 0 on failure
int get_item(int id, Item* out) {
    if (!out) return 0;

    FILE* f = fopen(DATA_FILE, "rb");
    if (!f) return 0;

    Item temp;
    while (fread(&temp, sizeof(Item), 1, f) == 1) {
        if (temp.id == id && temp.is_deleted == 0) {
            *out = temp;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

// Returns 1 on success, 0 on failure
int update_item(int id, const Item* updated) {
    if (!updated) return 0;

    FILE* f = fopen(DATA_FILE, "r+b");
    if (!f) return 0;

    Item temp;
    long pos = 0;
    int found = 0;

    while (fread(&temp, sizeof(Item), 1, f) == 1) {
        if (temp.id == id && temp.is_deleted == 0) {
            fseek(f, pos, SEEK_SET);
            fwrite(updated, sizeof(Item), 1, f);
            found = 1;
            break;
        }
        pos = ftell(f);
    }
    fclose(f);
    return found;
}

// Soft delete: sets is_deleted = 1
// Returns 1 on success, 0 on failure
int delete_item(int id) {
    FILE* f = fopen(DATA_FILE, "r+b");
    if (!f) return 0;

    Item temp;
    long pos = 0;
    int found = 0;

    while (fread(&temp, sizeof(Item), 1, f) == 1) {
        if (temp.id == id && temp.is_deleted == 0) {
            temp.is_deleted = 1;
            fseek(f, pos, SEEK_SET);
            fwrite(&temp, sizeof(Item), 1, f);
            found = 1;
            break;
        }
        pos = ftell(f);
    }
    fclose(f);
    return found;
}

// Returns the number of items copied into buffer
int list_items(Item* buffer, int max_items) {
    if (!buffer || max_items <= 0) return 0;

    FILE* f = fopen(DATA_FILE, "rb");
    if (!f) return 0;

    Item temp;
    int count = 0;

    while (count < max_items && fread(&temp, sizeof(Item), 1, f) == 1) {
        if (temp.is_deleted == 0) {
            buffer[count++] = temp;
        }
    }
    fclose(f);
    return count;
}
