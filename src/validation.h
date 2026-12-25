#ifndef VALIDATION_H
#define VALIDATION_H
#include "common.h"

/* All format checks of the program are here */
int is_valid_account_id(const char *text);
int is_valid_name(const char *text);
int parse_amount(const char *text, long *kurus);   
CommandType parse_command(const char *text);
int is_valid_role(const char *text);
int is_valid_company(const char *text);

#endif
