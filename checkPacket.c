#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct FirewallRule {
    char ip[100];
    int port1;
    int port2;
};

int is_packet_accepted(const char *ip_address, int port, struct FirewallRule *rules, int rule_count) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(ip_address, rules[i].ip) == 0) {
            if ((port >= rules[i].port1 && port <= rules[i].port2) || (port == rules[i].port1)) {
                return 1;  // Packet is accepted
            }
        }
    }
    return 0;  // Packet is rejected
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: checkPacket <filename> <IPaddress> <port>\n");
        return 1;
    }

    char *filename = argv[1];
    char *ip_address = argv[2];
    int port = atoi(argv[3]);

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("File not found: %s\n", filename);
        return 1;
    }

    char line[100];
    struct FirewallRule rules[100];
    int rule_count = 0;

    while (fgets(line, sizeof(line), file)) {
        char rule_ip[100];
        int port1, port2;
        if (sscanf(line, "%s %d-%d", rule_ip, &port1, &port2) == 3) {
            strcpy(rules[rule_count].ip, rule_ip);
            rules[rule_count].port1 = port1;
            rules[rule_count].port2 = port2;
            rule_count++;
        } else if (sscanf(line, "%s %d", rule_ip, &port1) == 2) {
            strcpy(rules[rule_count].ip, rule_ip);
            rules[rule_count].port1 = port1;
            rules[rule_count].port2 = port1;  // Single port rule
            rule_count++;
        }
    }

    fclose(file);

    int accepted = is_packet_accepted(ip_address, port, rules, rule_count);

    if (accepted) {
        printf("Packet from %s and port %d accepted\n", ip_address, port);
    } else {
        printf("Packet from %s and port %d rejected\n", ip_address, port);
    }

    return 0;
}
