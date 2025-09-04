#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Video {
    int id;
    char subject[50];
    char topic[100];
    int duration;
    char date[20];
    char url[100];   // changed from char to char array
} Video;

typedef struct Node {
    Video video;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct PlayList {
    Node *head;
    Node *tail;
    Node *current;
} PlayList;

Node *create_node(Video v) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->video = v;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

void init_playlist(PlayList *p) {
    p->head = NULL;
    p->tail = NULL;
    p->current = NULL;
}

void add_video(PlayList *p, Video v) {
    Node *newNode = create_node(v);
    if (p->head == NULL) {
        p->head = newNode;
        p->tail = newNode;
    } else {
        p->tail->next = newNode;
        newNode->prev = p->tail;
        p->tail = newNode;
    }
}

void play_forward(PlayList *p) {
    Node *curr = p->head;
    if (curr == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    printf("Playing videos forward:\n");
    while (curr != NULL) {
        printf("ID: %d, Subject: %s, Topic: %s, Duration: %d, Date: %s, URL: %s\n",
            curr->video.id, curr->video.subject, curr->video.topic,
            curr->video.duration, curr->video.date, curr->video.url);
        curr = curr->next;
    }
}

void play_backward(PlayList *p) {
    Node *curr = p->tail;
    if (curr == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    printf("Playing videos backward:\n");
    while (curr != NULL) {
        printf("ID: %d, Subject: %s, Topic: %s, Duration: %d, Date: %s, URL: %s\n",
            curr->video.id, curr->video.subject, curr->video.topic,
            curr->video.duration, curr->video.date, curr->video.url);
        curr = curr->prev;
    }
}

void remove_video(PlayList *p, int id) {
    Node *curr = p->head;
    while (curr != NULL && curr->video.id != id) {
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Video with ID %d not found.\n", id);
        return;
    }
    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    } else {
        p->head = curr->next;
    }
    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    } else {
        p->tail = curr->prev;
    }
    printf("Video with ID %d deleted.\n", id);
    free(curr);
}

void print_menu() {
    printf("\n--- Playlist Menu ---\n");
    printf("1. Add a video\n");
    printf("2. Remove a video\n");
    printf("3. Play forward\n");
    printf("4. Play backward\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

void add_video_from_input(PlayList *p, int *idCounter) {
    Video v;
    v.id = (*idCounter)++;
    
    printf("Enter subject: ");
    getchar();
    fgets(v.subject, sizeof(v.subject), stdin);
    v.subject[strcspn(v.subject, "\n")] = '\0';  
    
    printf("Enter topic: ");
    fgets(v.topic, sizeof(v.topic), stdin);
    v.topic[strcspn(v.topic, "\n")] = '\0';

    printf("Enter duration : ");
    scanf("%d", &v.duration);
    
    printf("Enter date  ");
    getchar(); 
    fgets(v.date, sizeof(v.date), stdin);
    v.date[strcspn(v.date, "\n")] = '\0';

    sprintf(v.url, "url%d", v.id);
    
    add_video(p, v);
    printf("Video added with ID %d.\n", v.id);
}

int main() {
    PlayList p;
    init_playlist(&p);

    int idCounter = 1;
    
   
    FILE *fileptr = fopen("hello.txt", "r");
    if (fileptr != NULL) {
        Video vTemp;
        int i = 0;
        char ch;
        
        
        strcpy(vTemp.date, "2023-01-02");
        vTemp.duration = 100;
        strcpy(vTemp.subject, "Math");
        
        char topic_buffer[100];
        i = 0;
        
        while ((ch = fgetc(fileptr)) != EOF) {
            if (ch == '-') {
                topic_buffer[i] = '\0';
                strcpy(vTemp.topic, topic_buffer);
                vTemp.id = idCounter++;
                sprintf(vTemp.url, "url%d", vTemp.id);
                add_video(&p, vTemp);
                i = 0;
            } else {
                if (i < sizeof(topic_buffer) - 1)
                    topic_buffer[i++] = ch;
            }
        }
        if (i > 0) {
            topic_buffer[i] = '\0';
            strcpy(vTemp.topic, topic_buffer);
            vTemp.id = idCounter++;
            sprintf(vTemp.url, "url%d", vTemp.id);
            add_video(&p, vTemp);
        }
        fclose(fileptr);
    } else {
        printf("No file found or error opening file.\n");
    }

    int choice;
    do {
        print_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_video_from_input(&p, &idCounter);
                break;
            case 2: {
                int id;
                printf("Enter video ID to remove: ");
                scanf("%d", &id);
                remove_video(&p, id);
                break;
            }
            case 3:
                play_forward(&p);
                break;
            case 4:
                play_backward(&p);
                break;
            case 5:
                printf("Exiting playlist.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    Node *curr = p.head;
    while (curr != NULL) {
        Node *temp = curr;
        curr = curr->next;
        free(temp);
    }

    return 0;
}
