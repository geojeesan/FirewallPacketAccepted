#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct FirewallRule {
    char rule[100];
    char ip[100];
    int port;
};

int compare_rules(const void *a, const void *b) {
    struct FirewallRule *rule1 = (struct FirewallRule *)a;
    struct FirewallRule *rule2 = (struct FirewallRule *)b;

    int ip_compare = strcmp(rule1->ip, rule2->ip);
    if (ip_compare != 0) {
        return ip_compare;
    }

    return rule1->port - rule2->port;
}

int main() {
    char filename[] = "readAddresses.txt";
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("File not found: %s\n", filename);
        return 1;
    }

    char line[100];
    struct FirewallRule rules[100];
    int rule_count = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");

        if (token != NULL) {
            strcpy(rules[rule_count].rule, line);
            strcpy(rules[rule_count].ip, token);

            token = strtok(NULL, " \n");

            if (token != NULL && strchr(token, '-') != NULL) {
                // Port range
                int port1, port2;
                if (sscanf(token, "%d-%d", &port1, &port2) == 2) {
                    rules[rule_count].port = port1;
                } else {
                    printf("Ill formed rule: %s", line);
                    continue;
                }
            } else if (token != NULL) {
                // Single port
                if (sscanf(token, "%d", &rules[rule_count].port) != 1) {
                    printf("Ill formed rule: %s", line);
                    continue;
                }
            }

            rule_count++;
        } else {
            printf("Ill formed rule: %s", line);
        }
    }

    qsort(rules, rule_count, sizeof(struct FirewallRule), compare_rules);

    for (int i = 0; i < rule_count; i++) {
        printf("%s %d\n", rules[i].ip, rules[i].port);
    }

    fclose(file);

    return 0;
}
