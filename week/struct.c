#include <stdio.h>

typedef struct 
{
    char *name;
    int age;
    float gpa;
}
Person;

int main(void)
{
    Person s[2];

    s[0].name = "Apple";
    s[0].age = 14;
    s[0].gpa = 4.1;

    s[1].name = "Book";
    s[1].age = 17;
    s[1].gpa = 4.9;

    printf("Name: %s Age: %i GPA: %.4f\n",s[0].name,s[0].age,s[0].gpa);
    printf("Name: %s Age: %i GPA: %.4f\n",s[1].name,s[1].age,s[1].gpa);
}