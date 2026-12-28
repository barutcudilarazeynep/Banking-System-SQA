#ifndef COMMON_H
#define COMMON_H

#define ID_LEN 6
#define MAX_NAME_CHARS 20
#define NAME_LEN 81
#define MAX_ACCOUNTS 100000
#define MAX_HISTORY 10000
#define MAX_TX_COUNT 999999999

#define MAX_BALANCE 9999999L
#define AMOUNT_CAP_LIRA 1000000L
#define FEE_SP 5L
#define FEE_NP 10L
#define LIMIT_WITHDRAWAL 50000L
#define LIMIT_TRANSFER 100000L
#define LIMIT_PAYBILL 200000L

typedef enum { PLAN_SP, PLAN_NP } Plan;
typedef enum { STATUS_ACTIVE, STATUS_DISABLED } Status;
typedef enum {
    CMD_INVALID, CMD_LOGIN, CMD_LOGOUT,
    CMD_WITHDRAWAL, CMD_TRANSFER, CMD_PAYBILL, CMD_DEPOSIT,
    CMD_CREATE, CMD_DELETE, CMD_DISABLE, CMD_CHANGEPLAN
} CommandType;

typedef struct {
    char id[ID_LEN];
    char owner[NAME_LEN];
    Status status;
    long balance;
    Plan plan;
    int transaction_count;
    int created_this_session;
    int deleted;
} Account;

typedef struct {
    int logged_in;
    int is_admin;
    char owner[NAME_LEN];
    long withdrawn;
    long transferred;
    long paid[3];
} Session;

typedef struct {
    CommandType command;
    char account_id[ID_LEN];
    char target_id[ID_LEN];
    char owner[NAME_LEN];
    long amount;
    char company[3];
} Record;

typedef struct {
    Account accounts[MAX_ACCOUNTS];
    int account_count;
    Record history[MAX_HISTORY];
    int history_count;
} Bank;

Account *find_account(Bank *bank, const char *id);

#endif
