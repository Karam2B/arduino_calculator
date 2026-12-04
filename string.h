#ifndef STRING_H
#define STRING_H

typedef struct String String;


#ifdef __cplusplus
extern "C" {
#endif

String *new_string(void);
String *new_string_from_double(double value);
void free_string(String *string);
void set_string(String *string, char *text);
void clear_string(String *string);
void append_string(String *string, char character);
char *string_data(String *string);

char *last_fifteen(char *string);
char before_last_fifteen(char *string);

#ifdef __cplusplus
}
#endif

#endif
