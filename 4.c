#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
};

int main() {
    int capacity, operations;
    scanf("%d %d", &capacity, &operations);

    struct Book shelf[capacity];
    int count = 0;

    for (int i = 0; i < operations; i++) {
        char cmd[10];
        scanf("%s", cmd);

        if (strcmp(cmd, "ADD") == 0) {
            int id, pop;
            scanf("%d %d", &id, &pop);

            int pos = -1;
            for (int j = 0; j < count; j++)
                if (shelf[j].id == id) pos = j;

            if (pos != -1) {
                shelf[pos].popularity = pop;
                struct Book temp = shelf[pos];
                for (int k = pos; k > 0; k--) shelf[k] = shelf[k-1];
                shelf[0] = temp;
            } else {
                if (count < capacity) count++;
                for (int k = count-1; k > 0; k--) shelf[k] = shelf[k-1];
                shelf[0].id = id;
                shelf[0].popularity = pop;
            }

        } else if (strcmp(cmd, "ACCESS") == 0) {
            int id;
            scanf("%d", &id);

            int pos = -1;
            for (int j = 0; j < count; j++)
                if (shelf[j].id == id) pos = j;

            if (pos != -1) {
                printf("%d\n", shelf[pos].popularity);
                struct Book temp = shelf[pos];
                for (int k = pos; k > 0; k--) shelf[k] = shelf[k-1];
                shelf[0] = temp;
            } else {
                printf("-1\n");
            }
        }
    }

    return 0;
}