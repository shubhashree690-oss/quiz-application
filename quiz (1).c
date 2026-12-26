/*
 * Quiz Application
 * Concepts: arrays, strings, functions, text file handling, error handling
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define QUESTION_FILE "questions.txt"
#define SCORE_FILE    "scores.txt"
#define MAX_Q   50
#define LEN     150
#define OPT_LEN 50

char question[MAX_Q][LEN];
char option[MAX_Q][4][OPT_LEN];
char answer[MAX_Q];
int  total = 0;

/* ---------- function prototypes ---------- */
void readLine(const char *prompt, char str[], int size);
int  loadQuestions(void);
void addQuestion(void);
void takeQuiz(void);
void viewQuestions(void);
void viewScores(void);
void searchScore(void);

/* reads one line, removes the newline and discards extra characters */
void readLine(const char *prompt, char str[], int size)
{
    int c;
    printf("%s", prompt);
    if (fgets(str, size, stdin) == NULL)
        exit(0);
    if (strchr(str, '\n') == NULL)
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    str[strcspn(str, "\n")] = '\0';
}

/* file format: question|optionA|optionB|optionC|optionD|answer */
int loadQuestions(void)
{
    char line[LEN + 4 * OPT_LEN + 10];
    char *part[6];
    int i;
    FILE *fp = fopen(QUESTION_FILE, "r");

    total = 0;
    if (fp == NULL)
        return 0;
    while (total < MAX_Q && fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        part[0] = strtok(line, "|");
        for (i = 1; i < 6; i++)
            part[i] = strtok(NULL, "|");
        if (part[5] == NULL)
            continue;                       /* skip damaged lines */
        snprintf(question[total], LEN, "%s", part[0]);
        for (i = 0; i < 4; i++)
            snprintf(option[total][i], OPT_LEN, "%s", part[i + 1]);
        answer[total] = part[5][0];
        total++;
    }
    fclose(fp);
    return total;
}

void addQuestion(void)
{
    char q[LEN], opt[4][OPT_LEN], ans[10], prompt[20];
    int i;
    FILE *fp;

    if (loadQuestions() >= MAX_Q) {
        printf("Error: question bank is full.\n");
        return;
    }
    readLine("Enter question : ", q, LEN);
    if (strlen(q) == 0 || strchr(q, '|') != NULL) {
        printf("Error: question is empty or contains '|'.\n");
        return;
    }
    for (i = 0; i < 4; i++) {
        sprintf(prompt, "Option %c : ", 'A' + i);
        readLine(prompt, opt[i], OPT_LEN);
        if (strlen(opt[i]) == 0 || strchr(opt[i], '|') != NULL) {
            printf("Error: option is empty or contains '|'.\n");
            return;
        }
    }
    readLine("Correct option (A-D) : ", ans, sizeof(ans));
    ans[0] = toupper((unsigned char)ans[0]);
    if (strlen(ans) != 1 || ans[0] < 'A' || ans[0] > 'D') {
        printf("Error: answer must be A, B, C or D.\n");
        return;
    }
    fp = fopen(QUESTION_FILE, "a");
    if (fp == NULL) {
        printf("Error: cannot open file.\n");
        return;
    }
    fprintf(fp, "%s|%s|%s|%s|%s|%c\n",
            q, opt[0], opt[1], opt[2], opt[3], ans[0]);
    fclose(fp);
    printf("Question added successfully.\n");
}

void takeQuiz(void)
{
    char name[30], ans[10];
    int i, j, score = 0;
    FILE *fp;

    if (loadQuestions() == 0) {
        printf("No questions found. Add questions first.\n");
        return;
    }
    readLine("Enter your name : ", name, sizeof(name));
    if (strlen(name) == 0 || strchr(name, '|') != NULL) {
        printf("Error: invalid name.\n");
        return;
    }
    for (i = 0; i < total; i++) {
        printf("\nQ%d. %s\n", i + 1, question[i]);
        for (j = 0; j < 4; j++)
            printf("  %c) %s\n", 'A' + j, option[i][j]);
        do {
            readLine("Your answer (A-D): ", ans, sizeof(ans));
            ans[0] = toupper((unsigned char)ans[0]);
        } while (strlen(ans) != 1 || ans[0] < 'A' || ans[0] > 'D');

        if (ans[0] == answer[i]) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong. Correct answer: %c\n", answer[i]);
        }
    }
    printf("\n%s, your score: %d / %d (%.1f%%)\n",
           name, score, total, 100.0 * score / total);

    fp = fopen(SCORE_FILE, "a");
    if (fp == NULL) {
        printf("Error: score could not be saved.\n");
        return;
    }
    fprintf(fp, "%s|%d|%d\n", name, score, total);
    fclose(fp);
}

void viewQuestions(void)
{
    int i;
    if (loadQuestions() == 0) {
        printf("No questions found.\n");
        return;
    }
    for (i = 0; i < total; i++)
        printf("%d. %s [Answer: %c]\n", i + 1, question[i], answer[i]);
    printf("Total questions: %d\n", total);
}

void viewScores(void)
{
    char name[30];
    int score, max;
    FILE *fp = fopen(SCORE_FILE, "r");

    if (fp == NULL) {
        printf("No scores found.\n");
        return;
    }
    printf("\n%-20s %s\n", "Name", "Score");
    printf("--------------------------\n");
    while (fscanf(fp, " %29[^|]|%d|%d", name, &score, &max) == 3)
        printf("%-20s %d/%d\n", name, score, max);
    fclose(fp);
}

void searchScore(void)
{
    char key[30], name[30];
    int score, max, found = 0;
    FILE *fp = fopen(SCORE_FILE, "r");

    if (fp == NULL) {
        printf("No scores found.\n");
        return;
    }
    readLine("Enter name to search: ", key, sizeof(key));
    while (fscanf(fp, " %29[^|]|%d|%d", name, &score, &max) == 3) {
        if (strcmp(name, key) == 0) {
            printf("%s scored %d/%d\n", name, score, max);
            found = 1;
        }
    }
    fclose(fp);
    if (!found)
        printf("No score found for %s.\n", key);
}

int main(void)
{
    char input[10];
    int choice;

    do {
        printf("\n===== QUIZ APPLICATION =====\n");
        printf("1. Take quiz\n");
        printf("2. Add question\n");
        printf("3. View all questions\n");
        printf("4. View all scores\n");
        printf("5. Search score by name\n");
        printf("6. Exit\n");
        readLine("Enter your choice: ", input, sizeof(input));
        choice = atoi(input);

        switch (choice) {
            case 1: takeQuiz();      break;
            case 2: addQuestion();   break;
            case 3: viewQuestions(); break;
            case 4: viewScores();    break;
            case 5: searchScore();   break;
            case 6: printf("Thank you.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);
    return 0;
}
