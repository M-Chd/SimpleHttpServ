#include "file.h"

char* openFileFromRequest(const char* path)
{
    char buffer[BUFFER_SIZE];
    FILE* file = NULL;
    size_t bytesRead;
    char* fileName = NULL;
    char* newPath = "./templates";
    
    /*Open file*/
    if (strcmp(path,"/") == 0)
    {
        if (!file)
        {
            printf("Error, cant open the file\n");
            fclose(file);
            return NULL;
        }

        printf("Opening file...\n");
        file = fopen("./templates/index.html","rb");
        fileName = "./templates/index.html";
    }
    else
    {
        strcat(newPath,path);
        fileName = newPath;

        printf("Opening: %s\n", fileName);
        file = fopen(newPath, "rb");
        if (!file)
        {
            printf("Error, cant open the file\n");
            fclose(file);
            return NULL;
        }
    }

    /*Allocate for the header*/
    fseek(file,0,SEEK_END);
    size_t fileSize = ftell(file);
    rewind(file);

    char* content = malloc(fileSize + 1);
    if (!content)
    {
        printf("[ERROR] Failed memory allocation...\n");
        free(content);
    }

    bytesRead = fread(content,1,fileSize,file);
    content[fileSize] = '\0';

    fclose(file);
    return content;
}

char* buildHttpHeader(char* content, int errorCode)
{
    
}

/*
* 1. Ouvrir le fichier                ] openFile(path) -> contenu du file
* 2. Recuperer le contenu du fichier  ]
* 
* 3. Creer le Header HTTP                           ] buildHttpHeader(content,errorCode) -> struct Header
* 4. Append le contenu avec le header HTTP          ]
* 5. Return le header pour que le serveur le send   ]
*/

/*Faut il vrm une struct pour le header ?*/