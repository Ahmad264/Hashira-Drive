#include "cJSON.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 10000

long long base_to_dec(const char* val, int base) {
    long long res = 0;
    int len = strlen(val);
    for(int i = 0; i < len; i++) {
        res *= base;
        char ch = val[i];
        if (ch >= '0' && ch <= '9')
            res += ch - '0';
        else if (ch >= 'a' && ch <= 'z')
            res += ch - 'a' + 10;
        else if (ch >= 'A' && ch <= 'Z')
            res += ch - 'A' + 10;
    }
    return res;
}

int main() {
    char json_data[MAX_FILE_SIZE];
    FILE* f = fopen("testcase1.json", "rb");
    if (!f) {
        printf("Failed to open testcase1.json\n");
        return 1;
    }
    size_t read_bytes = fread(json_data, 1, MAX_FILE_SIZE - 1, f);
    json_data[read_bytes] = '\0';
    fclose(f);

    cJSON* doc = cJSON_Parse(json_data);
    if (!doc) {
        printf("Invalid JSON format!\n");
        return 1;
    }
    cJSON* keys = cJSON_GetObjectItemCaseSensitive(doc, "keys");
    int k = cJSON_GetObjectItem(keys, "k")->valueint;

    long long roots[10];
    int root_count = 0;
    for (int i = 1; root_count < k; i++) {
        char idx[10];
        sprintf(idx, "%d", i);
        cJSON* obj = cJSON_GetObjectItem(doc, idx);
        if (obj) {
            int base = atoi(cJSON_GetObjectItem(obj, "base")->valuestring);
            const char* val = cJSON_GetObjectItem(obj, "value")->valuestring;
            roots[root_count++] = base_to_dec(val, base);
        }
    }

    printf("Decimal roots:\n");
    for(int i = 0; i < k; i++) {
        printf("%lld\n", roots[i]);
    }

    // c assumed as 0
    printf("Constant c: 0\n");

    cJSON_Delete(doc);
    return 0;
}