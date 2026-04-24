#include <stdio.h>
#include <string.h>

#define MAX 100
#define URL_LENGTH 100

// Stack structure
typedef struct {
    char data[MAX][URL_LENGTH];
    int top;
} Stack;

// Initialize stack
void init(Stack *s) {
    s->top = -1;
}

// Check if empty
int isEmpty(Stack *s) {
    return s->top == -1;
}

// Push
void push(Stack *s, char url[]) {
    if (s->top < MAX - 1) {
        strcpy(s->data[++(s->top)], url);
    }
}

// Pop
void pop(Stack *s, char result[]) {
    if (!isEmpty(s)) {
        strcpy(result, s->data[(s->top)--]);
    }
}

// Browser History structure
typedef struct {
    char current[URL_LENGTH];
    Stack backStack;
    Stack forwardStack;
} BrowserHistory;

// Initialize browser
void initBrowser(BrowserHistory *bh, char homepage[]) {
    strcpy(bh->current, homepage);
    init(&bh->backStack);
    init(&bh->forwardStack);
}

// Visit new page
void visit(BrowserHistory *bh, char url[]) {
    push(&bh->backStack, bh->current);
    strcpy(bh->current, url);
    init(&bh->forwardStack); // clear forward stack
}

// Go back
void back(BrowserHistory *bh) {
    if (!isEmpty(&bh->backStack)) {
        push(&bh->forwardStack, bh->current);
        pop(&bh->backStack, bh->current);
    }
}

// Go forward
void forward(BrowserHistory *bh) {
    if (!isEmpty(&bh->forwardStack)) {
        push(&bh->backStack, bh->current);
        pop(&bh->forwardStack, bh->current);
    }
}

// Display state
void display(BrowserHistory *bh) {
    printf("\nCurrent Page: %s\n", bh->current);

    printf("Back Stack: ");
    for (int i = 0; i <= bh->backStack.top; i++) {
        printf("%s ", bh->backStack.data[i]);
    }

    printf("\nForward Stack: ");
    for (int i = 0; i <= bh->forwardStack.top; i++) {
        printf("%s ", bh->forwardStack.data[i]);
    }
    printf("\n");
}

// Main function
int main() {
    BrowserHistory bh;
    initBrowser(&bh, "google.com");

    visit(&bh, "youtube.com");
    visit(&bh, "github.com");

    back(&bh);
    back(&bh);
    forward(&bh);

    visit(&bh, "linkedin.com");

    display(&bh);

    return 0;
}