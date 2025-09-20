#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void findWord(const char *key);
void addWord(const char *word, const char *definition);
void updateWord(const char *word, const char *new_definition);
void deleteWord(const char *word);

int main(){
    int choice;
    char word[50];
    char definition[200];

    while(1){
        printf("\n/*/--------- Word Dictionary ------------/*/\n");
        printf("Choose from below:\n");
        printf("1. Add a new word\n");
        printf("2. Find a word\n");
        printf("3. Update a word\n");
        printf("4. Delete a word\n");
        printf("5. Exit\n");
        scanf("%d", &choice);
        getchar();
        switch(choice){
            case 1:
                printf("Enter the word: ");
                fgets(word, sizeof(word), stdin);
                word[strcspn(word, "\n")] = 0;

                printf("Enter the definition: ");
                fgets(definition, sizeof(definition), stdin);
                definition[strcspn(definition, "\n")] = 0;

                printf("you entered %s: %s\n", word, definition);

                addWord(word, definition);
                break;
            case 2:
                printf("Enter the word to find: ");
                fgets(word, sizeof(word), stdin);
                word[strcspn(word, "\n")] = 0;

                findWord(word);
                break;
            case 3:
                printf("Enter the word to update: ");
                fgets(word, sizeof(word), stdin);
                word[strcspn(word, "\n")] = 0;

                printf("Enter the new definition: ");
                fgets(definition, sizeof(definition), stdin);
                definition[strcspn(definition, "\n")] = 0;

                updateWord(word, definition);
                break;
            case 4:
                printf("Enter the word to delete: ");
                fgets(word, sizeof(word), stdin);
                word[strcspn(word, "\n")] = 0;

                deleteWord(word);
                break;
            case 5:
                printf("Exiting program.... Bye!!!\n");
                exit(0);
            default:
                printf("Invalid choice, Please try again.\n");

        }

    }

    return 0;
}

void findWord(const char *key){
    FILE *dictionary_file;
    dictionary_file = fopen("dictionary.txt", "r");

    if(dictionary_file == NULL){
        printf("Error: Failed to open the dictionary file\n");
    }

    char word[50];
    char definition[200];
    int found = 0;
    while(fscanf(dictionary_file, "%49[^:]:%199[^\n]\n", word, definition)!=EOF){
        if(strcmp(word, key) == 0){
            printf("Definition for %s:%s\n", key, definition);
            found = 1;
            break;
        }
    }

    if(found == 0){
        printf("Sorry, no defintion found for %s\n", key);
    }
    fclose(dictionary_file);
}

void addWord(const char *word, const char *definition){
    FILE *dictionary_file;
    dictionary_file = fopen("dictionary.txt", "a");
    if(dictionary_file == NULL){
        printf("Error: Could not open the dictionary file!\n");
        return;
    }
    fprintf(dictionary_file, "%s: %s\n", word, definition);
    fclose(dictionary_file);
    printf("Word %s added succesfully\n", word);
}

void updateWord(const char *word, const char *new_definition){
    FILE *dictionary_file = fopen("dictionary.txt", "r");
    FILE *temp_file = fopen("temp.txt", "w");

    if(dictionary_file == NULL || temp_file == NULL){
        printf("Error: Could not open files!\n");
        if(dictionary_file) fclose(dictionary_file);
        if(temp_file) fclose(temp_file);
        return;
    }

    char file_word[50];
    char file_definition[200];
    int found = 0;
    while(fscanf(dictionary_file, "%49[^:]:%199[^\n]\n", file_word, file_definition) != EOF){
        if(strcmp(word, file_word) == 0){
            fprintf(temp_file, "%s: %s\n", word, new_definition);
            found = 1;
        }else{
            fprintf(temp_file, "%s: %s", file_word, file_definition);
        }
    }

    fclose(dictionary_file);
    fclose(temp_file);
    remove("dictionary.txt");
    rename("temp.txt", "dictionary.txt");
    if(found){
        printf("Definition for %s updated successufully\n", word);
    }else{
        printf("Word %s was not found for updating definition\n", word);
    }
}

void deleteWord(const char *word){
    FILE *dictionary_file = fopen("dictionary.txt", "r");
    FILE *temp_file = fopen("temp.txt", "w");

    if(dictionary_file == NULL || temp_file == NULL){
        printf("Failed to open files!\n");
        if(dictionary_file) fclose(dictionary_file);
        if(temp_file) fclose(temp_file);
        return;
    }

    char file_word[50];
    char file_definition[200];
    int found = 0;
    while(fscanf(dictionary_file, "%49[^:]:%199[^\n]\n", file_word, file_definition) != EOF){
        if(strcmp(word, file_word) == 0){
            found = 1;
        }else{
            fprintf(temp_file, "%s: %s\n", file_word, file_definition);
        }
    }
    fclose(dictionary_file);
    fclose(temp_file);
    remove("dictionary.txt");
    rename("temp.txt", "dictionary.txt");
    if(found){
        printf("Word %s deleted successufully\n", word);
    }else{
        printf("Word %s was not found for deletion\n", word);
    }
}