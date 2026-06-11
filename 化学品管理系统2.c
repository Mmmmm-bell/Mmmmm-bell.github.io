#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <windows.h>
#include <locale.h>

#define MAX_CHEMICALS 100
#define MAX_RECORDS 200
#define MAX_NAME_LENGTH 50
#define MAX_LOCATION_LENGTH 30
#define MAX_USERNAME_LENGTH 20

// 化学品结构体
typedef struct {
    char id[10];
    char name[MAX_NAME_LENGTH];
    char category[20];
    float quantity;
    char unit[10];
    char storage_location[MAX_LOCATION_LENGTH];
    char purchase_date[11];
    char expiration_date[11];
    int status;
} Chemical;

// 操作记录结构体
typedef struct {
    int record_id;
    char chemical_id[10];
    char operation_type[20];
    float quantity;
    char Operator[MAX_USERNAME_LENGTH];
    char operation_date[11];
    char remarks[50];
} OperationRecord;

// 用户结构体
typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[20];
    int role;
} User;

// 系统数据总结构体
typedef struct {
    Chemical chemicals[MAX_CHEMICALS];
    int chemical_count;
    OperationRecord records[MAX_RECORDS];
    int record_count;
    User users[10];
    int user_count;
    int current_user_index;
} SystemData;

// 函数声明
void initialize_system(SystemData *sys);
void login(SystemData *sys);
void main_menu(SystemData *sys);
void manage_chemicals(SystemData *sys);
void manage_records(SystemData *sys);
void manage_users(SystemData *sys);
void system_settings(SystemData *sys);
void backup_data(SystemData *sys);
void restore_data(SystemData *sys);
void search_chemicals(SystemData *sys);
void generate_reports(SystemData *sys);
void add_chemical(SystemData *sys);
void edit_chemical(SystemData *sys);
void delete_chemical(SystemData *sys);
void view_chemicals(SystemData *sys);
void add_record(SystemData *sys, char *chemical_id, char *operation_type, float quantity, char *remarks);
void view_records(SystemData *sys);
void add_user(SystemData *sys);
void edit_user(SystemData *sys);
void delete_user(SystemData *sys);
void view_users(SystemData *sys);
void change_password(SystemData *sys);
int validate_date(const char *date);
int is_date_expired(const char *expiration_date);
void get_current_date(char *date);
int save_data(SystemData *sys);
int load_data(SystemData *sys);
void clear_screen();
void pause_screen();
void clear_buffer();

// 清屏
void clear_screen() {
    system("cls");
}

// 清空输入缓冲区
void clear_buffer() {
    while (getchar() != '\n');
}

// 暂停界面
void pause_screen() {
    printf("按回车键继续...");
    clear_buffer();
}

// 主函数
int main() {
    // UTF8编码解决乱码
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, ".UTF8");

    SystemData sys;
    initialize_system(&sys);
    login(&sys);
    main_menu(&sys);
    
    // 退出前保存数据
    if (!save_data(&sys)) {
        printf("数据保存失败！\n");
    }
    system("pause");
    return 0;
}

// 初始化系统
void initialize_system(SystemData *sys) {
    sys->chemical_count = 0;
    sys->record_count = 0;
    sys->user_count = 0;
    sys->current_user_index = -1;
    
    // 默认管理员账号
    User admin;
    strcpy(admin.username, "a");
    strcpy(admin.password, "a123");
    admin.role = 0;
    sys->users[sys->user_count++] = admin;
}

// 用户登录
void login(SystemData *sys) {
    char username[MAX_USERNAME_LENGTH];
    char password[20];
    int attempts = 3;
    
    while (attempts > 0) {
        clear_screen();
        printf("===== 实验室化学品管理系统 登录界面 =====\n");
        printf("默认账号：a      默认密码：a123\n");
        printf("用户名：");
        scanf("%s", username);
        printf("密码：");
        scanf("%s", password);
        clear_buffer();
        
        for (int i = 0; i < sys->user_count; i++) {
            if (strcmp(sys->users[i].username, username) == 0 && 
                strcmp(sys->users[i].password, password) == 0) {
                sys->current_user_index = i;
                printf("登录成功，欢迎 %s\n", username);
                pause_screen();
                return;
            }
        }
        
        attempts--;
        printf("用户名或密码错误，剩余 %d 次尝试机会\n", attempts);
        pause_screen();
    }
    
    printf("登录次数用尽，系统退出\n");
    exit(1);
}

// 主菜单
void main_menu(SystemData *sys) {
    int choice;
    
    while (1) {
        clear_screen();
        printf("===== 实验室化学品管理系统 =====\n");
        printf("当前用户：%s (角色：%s)\n", 
               sys->users[sys->current_user_index].username,
               sys->users[sys->current_user_index].role == 0 ? "管理员" : "普通用户");
        printf("--------------------------------\n");
        printf("1. 化学品管理\n");
        printf("2. 操作记录管理\n");
        printf("3. 用户管理\n");
        printf("4. 系统设置\n");
        printf("5. 数据备份与恢复\n");
        printf("6. 化学品查询\n");
        printf("7. 报表生成\n");
        printf("0. 退出系统\n");
        printf("--------------------------------\n");
        printf("请选择：");
        scanf("%d", &choice);
        clear_buffer();
        
        switch (choice) {
            case 1:
                manage_chemicals(sys);
                break;
            case 2:
                manage_records(sys);
                break;
            case 3:
                if (sys->users[sys->current_user_index].role == 0) {
                    manage_users(sys);
                } else {
                    printf("权限不足！\n");
                    pause_screen();
                }
                break;
            case 4:
                system_settings(sys);
                break;
            case 5:
                backup_data(sys);
                break;
            case 6:
                search_chemicals(sys);
                break;
            case 7:
                generate_reports(sys);
                break;
            case 0:
                printf("正在退出系统...\n");
                return;
            default:
                printf("无效选项，请重新选择！\n");
                pause_screen();
        }
    }
}

// 化学品管理子菜单
void manage_chemicals(SystemData *sys) {
    int choice;
    
    while (1) {
        clear_screen();
        printf("===== 化学品管理 =====\n");
        printf("1. 新增化学品\n");
        printf("2. 编辑化学品信息\n");
        printf("3. 删除化学品\n");
        printf("4. 查看化学品列表\n");
        printf("0. 返回主菜单\n");
        printf("--------------------------------\n");
        printf("请选择：");
        scanf("%d", &choice);
        clear_buffer();
        
        switch (choice) {
            case 1:
                add_chemical(sys);
                break;
            case 2:
                edit_chemical(sys);
                break;
            case 3:
                delete_chemical(sys);
                break;
            case 4:
                view_chemicals(sys);
                break;
            case 0:
                return;
            default:
                printf("无效选项，请重新选择！\n");
                pause_screen();
        }
    }
}

// 操作记录管理
void manage_records(SystemData *sys) {
    int choice;
    
    while (1) {
        clear_screen();
        printf("===== 操作记录管理 =====\n");
        printf("1. 查看操作记录\n");
        printf("0. 返回主菜单\n");
        printf("--------------------------------\n");
        printf("请选择：");
        scanf("%d", &choice);
        clear_buffer();
        
        switch (choice) {
            case 1:
                view_records(sys);
                break;
            case 0:
                return;
            default:
                printf("无效选项，请重新选择！\n");
                pause_screen();
        }
    }
}

// 用户管理
void manage_users(SystemData *sys) {
    int choice;
    
    while (1) {
        clear_screen();
        printf("===== 用户管理 =====\n");
        printf("1. 新增用户\n");
        printf("2. 删除用户\n");
        printf("3. 查看用户列表\n");
        printf("0. 返回主菜单\n");
        printf("--------------------------------\n");
        printf("请选择：");
        scanf("%d", &choice);
        clear_buffer();
        
        switch (choice) {
            case 1:
                add_user(sys);
                break;
            case 2:
                delete_user(sys);
                break;
            case 3:
                view_users(sys);
                break;
            case 0:
                return;
            default:
                printf("无效选项，请重新选择！\n");
                pause_screen();
        }
    }
}

// 系统设置
void system_settings(SystemData *sys) {
    int choice;
    
    while (1) {
        clear_screen();
        printf("===== 系统设置 =====\n");
        printf("1. 修改密码\n");
        printf("0. 返回主菜单\n");
        printf("--------------------------------\n");
        printf("请选择：");
        scanf("%d", &choice);
        clear_buffer();
        
        switch (choice) {
            case 1:
                change_password(sys);
                break;
            case 0:
                return;
            default:
                printf("无效选项，请重新选择！\n");
                pause_screen();
        }
    }
}

// 数据备份与恢复
void backup_data(SystemData *sys) {
    int choice;
    
    clear_screen();
    printf("===== 数据备份与恢复 =====\n");
    printf("1. 数据备份\n");
    printf("2. 数据恢复\n");
    printf("0. 返回主菜单\n");
    printf("--------------------------------\n");
    printf("请选择：");
    scanf("%d", &choice);
    clear_buffer();
    
    switch (choice) {
        case 1:
            if (save_data(sys)) {
                printf("数据备份成功！\n");
            } else {
                printf("数据备份失败！\n");
            }
            pause_screen();
            break;
        case 2:
            if (load_data(sys)) {
                printf("数据恢复成功！\n");
            } else {
                printf("数据恢复失败！\n");
            }
            pause_screen();
            break;
        case 0:
            return;
        default:
            printf("无效选项，请重新选择！\n");
            pause_screen();
    }
}

// 化学品查询
void search_chemicals(SystemData *sys) {
    int choice;
    char keyword[MAX_NAME_LENGTH];
    
    while (1) {
        clear_screen();
        printf("═══════════════ 化学品查询 ═══════════════\n");
        printf("  1. 按编号查询\n");
        printf("  2. 按名称查询\n");
        printf("  3. 按类别查询\n");
        printf("  4. 按存放位置查询\n");
        printf("  5. 查看待补货化学品\n");
        printf("  6. 查看已过期化学品\n");
        printf("  0. 返回主菜单\n");
        printf("────────────────────────────────────────────\n");
        printf("请选择：");
        scanf("%d", &choice);
        clear_buffer();
        
        if (choice >= 1 && choice <= 4) {
            printf("请输入查询关键词：");
            scanf("%s", keyword);
            clear_buffer();
        }
        
        clear_screen();
        printf("═══════════════ 查询结果 ═══════════════\n");
        // 固定宽度表头
        printf("┌──────┬────────────┬──────────┬──────┬──────┬────────────┬──────────┬──────────┬────────┐\n");
        printf("│ 编号 │    名称    │   类别   │ 数量 │ 单位 │  存放位置  │ 采购日期 │  有效期  │  状态  │\n");
        printf("├──────┼────────────┼──────────┼──────┼──────┼────────────┼──────────┼──────────┼────────┤\n");
        
        int found = 0;
        for (int i = 0; i < sys->chemical_count; i++) {
            int match = 0;
            
            switch (choice) {
                case 1:
                    match = (strstr(sys->chemicals[i].id, keyword) != NULL);
                    break;
                case 2:
                    match = (strstr(sys->chemicals[i].name, keyword) != NULL);
                    break;
                case 3:
                    match = (strstr(sys->chemicals[i].category, keyword) != NULL);
                    break;
                case 4:
                    match = (strstr(sys->chemicals[i].storage_location, keyword) != NULL);
                    break;
                case 5:
                    match = (sys->chemicals[i].status == 1);
                    break;
                case 6:
                    match = (sys->chemicals[i].status == 2);
                    break;
                default:
                    break;
            }
            
            if (match) {
                found = 1;
                char *sta = "正常";
                if(sys->chemicals[i].status == 1) sta = "待补货";
                if(sys->chemicals[i].status == 2) sta = "已过期";
                printf("│ %-4s │ %-10s │ %-8s │ %4.2f │ %-4s │ %-10s │ %-8s │ %-8s │ %-6s │\n",
                       sys->chemicals[i].id,
                       sys->chemicals[i].name,
                       sys->chemicals[i].category,
                       sys->chemicals[i].quantity,
                       sys->chemicals[i].unit,
                       sys->chemicals[i].storage_location,
                       sys->chemicals[i].purchase_date,
                       sys->chemicals[i].expiration_date,
                       sta);
            }
        }
        
        printf("└──────┴────────────┴──────────┴──────┴──────┴────────────┴──────────┴──────────┴────────┘\n");
        
        if (!found && choice >= 1 && choice <= 6) {
            printf("                    未找到相关记录\n");
        }
        
        pause_screen();
        if (choice == 0) return;
    }
}

// 报表生成
void generate_reports(SystemData *sys) {
    int choice;
    
    while (1) {
        clear_screen();
        printf("═══════════════ 报表生成 ═══════════════\n");
        printf("  1. 化学品库存报表\n");
        printf("  2. 化学品操作记录报表\n");
        printf("  3. 过期化学品报表\n");
        printf("  0. 返回主菜单\n");
        printf("────────────────────────────────────────────\n");
        printf("请选择：");
        scanf("%d", &choice);
        clear_buffer();
        
        switch (choice) {
            case 1: {
                clear_screen();
                printf("═══════════════ 化学品库存报表 ═══════════════\n");
                printf("生成日期：%s\n", __DATE__);
                printf("┌──────┬────────────┬──────────┬──────┬──────┬────────────┬──────────┬──────────┬────────┐\n");
                printf("│ 编号 │    名称    │   类别   │ 数量 │ 单位 │  存放位置  │ 采购日期 │  有效期  │  状态  │\n");
                printf("├──────┼────────────┼──────────┼──────┼──────┼────────────┼──────────┼──────────┼────────┤\n");
                
                for (int i = 0; i < sys->chemical_count; i++) {
                    char *sta = "正常";
                    if(sys->chemicals[i].status == 1) sta = "待补货";
                    if(sys->chemicals[i].status == 2) sta = "已过期";
                    printf("│ %-4s │ %-10s │ %-8s │ %4.2f │ %-4s │ %-10s │ %-8s │ %-8s │ %-6s │\n",
                           sys->chemicals[i].id,
                           sys->chemicals[i].name,
                           sys->chemicals[i].category,
                           sys->chemicals[i].quantity,
                           sys->chemicals[i].unit,
                           sys->chemicals[i].storage_location,
                           sys->chemicals[i].purchase_date,
                           sys->chemicals[i].expiration_date,
                           sta);
                }
                
                printf("└──────┴────────────┴──────────┴──────┴──────┴────────────┴──────────┴──────────┴────────┘\n");
                printf("                          总计：%d 种化学品\n", sys->chemical_count);
                pause_screen();
                break;
            }
            case 2: {
                clear_screen();
                printf("═══════════ 化学品操作记录报表 ═══════════\n");
                printf("生成日期：%s\n", __DATE__);
                printf("┌────────┬──────────────┬──────────┬──────┬──────────┬──────────┬──────────────────┐\n");
                printf("│ 记录号 │ 化学品编号   │ 操作类型 │ 数量 │ 操作人员 │ 操作日期 │      备注        │\n");
                printf("├────────┼──────────────┼──────────┼──────┼──────────┼──────────┼──────────────────┤\n");
                
                for (int i = 0; i < sys->record_count; i++) {
                    printf("│ %-6d │ %-12s │ %-8s │ %4.2f │ %-8s │ %-8s │ %-14s │\n",
                           sys->records[i].record_id,
                           sys->records[i].chemical_id,
                           sys->records[i].operation_type,
                           sys->records[i].quantity,
                           sys->records[i].Operator,
                           sys->records[i].operation_date,
                           sys->records[i].remarks);
                }
                
                printf("└────────┴──────────────┴──────────┴──────┴──────────┴──────────┴──────────────────┘\n");
                printf("                        总计：%d 条记录\n", sys->record_count);
                pause_screen();
                break;
            }
            case 3: {
                clear_screen();
                printf("═══════════════ 过期化学品报表 ═══════════════\n");
                printf("生成日期：%s\n", __DATE__);
                printf("┌──────┬────────────┬──────────┬──────┬──────┬────────────┬──────────┬──────────┐\n");
                printf("│ 编号 │    名称    │   类别   │ 数量 │ 单位 │  存放位置  │ 采购日期 │  有效期  │\n");
                printf("├──────┼────────────┼──────────┼──────┼──────┼────────────┼──────────┼──────────┤\n");
                
                int expired_count = 0;
                for (int i = 0; i < sys->chemical_count; i++) {
                    if (sys->chemicals[i].status == 2) {
                        expired_count++;
                        printf("│ %-4s │ %-10s │ %-8s │ %4.2f │ %-4s │ %-10s │ %-8s │ %-8s │\n",
                               sys->chemicals[i].id,
                               sys->chemicals[i].name,
                               sys->chemicals[i].category,
                               sys->chemicals[i].quantity,
                               sys->chemicals[i].unit,
                               sys->chemicals[i].storage_location,
                               sys->chemicals[i].purchase_date,
                               sys->chemicals[i].expiration_date);
                    }
                }
                
                printf("└──────┴────────────┴──────────┴──────┴──────┴────────────┴──────────┴──────────┘\n");
                printf("                          总计：%d 种过期化学品\n", expired_count);
                pause_screen();
                break;
            }
            case 0:
                return;
            default:
                printf("无效选项，请重新选择！\n");
                pause_screen();
        }
    }
}

// 新增化学品
void add_chemical(SystemData *sys) {
    if (sys->chemical_count >= MAX_CHEMICALS) {
        printf("化学品数量已达上限，无法新增！\n");
        pause_screen();
        return;
    }
    
    Chemical new_chemical;
    
    clear_screen();
    printf("===== 新增化学品 =====\n");
    
    printf("化学品编号：");
    scanf("%s", new_chemical.id);
    clear_buffer();
    
    for (int i = 0; i < sys->chemical_count; i++) {
        if (strcmp(sys->chemicals[i].id, new_chemical.id) == 0) {
            printf("该编号已存在！\n");
            pause_screen();
            return;
        }
    }
    
    printf("名称：");
    scanf("%s", new_chemical.name);
    clear_buffer();
    
    printf("类别（试剂/耗材/样品等）：");
    scanf("%s", new_chemical.category);
    clear_buffer();
    
    printf("数量：");
    scanf("%f", &new_chemical.quantity);
    clear_buffer();
    
    printf("单位（瓶/克/升等）：");
    scanf("%s", new_chemical.unit);
    clear_buffer();
    
    printf("存放位置：");
    scanf("%s", new_chemical.storage_location);
    clear_buffer();
    
    char date[11];
    while (1) {
        printf("采购日期(YYYY-MM-DD)：");
        scanf("%s", date);
        clear_buffer();
        if (validate_date(date)) {
            strcpy(new_chemical.purchase_date, date);
            break;
        } else {
            printf("日期格式错误，请重新输入！\n");
        }
    }
    
    while (1) {
        printf("有效期(YYYY-MM-DD)：");
        scanf("%s", date);
        clear_buffer();
        if (validate_date(date)) {
            strcpy(new_chemical.expiration_date, date);
            break;
        } else {
            printf("日期格式错误，请重新输入！\n");
        }
    }
    
    if (is_date_expired(new_chemical.expiration_date)) {
        new_chemical.status = 2;
    } else if (new_chemical.quantity < 10) {
        new_chemical.status = 1;
    } else {
        new_chemical.status = 0;
    }
    
    sys->chemicals[sys->chemical_count++] = new_chemical;
    
    char remarks[50];
    snprintf(remarks, sizeof(remarks), "新增化学品：%s", new_chemical.name);
    add_record(sys, new_chemical.id, "入库", new_chemical.quantity, remarks);
    
    printf("化学品新增成功！\n");
    pause_screen();
}

// 编辑化学品信息
void edit_chemical(SystemData *sys) {
    char id[10];
    int found = 0;
    
    clear_screen();
    printf("===== 编辑化学品信息 =====\n");
    printf("请输入要编辑的化学品编号：");
    scanf("%s", id);
    clear_buffer();
    
    for (int i = 0; i < sys->chemical_count; i++) {
        if (strcmp(sys->chemicals[i].id, id) == 0) {
            found = 1;
            Chemical original = sys->chemicals[i];
            
            printf("名称(%s)：", sys->chemicals[i].name);
            scanf("%s", sys->chemicals[i].name);
            clear_buffer();
            
            printf("类别(%s)：", sys->chemicals[i].category);
            scanf("%s", sys->chemicals[i].category);
            clear_buffer();
            
            printf("数量(%.2f)：", sys->chemicals[i].quantity);
            scanf("%f", &sys->chemicals[i].quantity);
            clear_buffer();
            
            printf("单位(%s)：", sys->chemicals[i].unit);
            scanf("%s", sys->chemicals[i].unit);
            clear_buffer();
            
            printf("存放位置(%s)：", sys->chemicals[i].storage_location);
            scanf("%s", sys->chemicals[i].storage_location);
            clear_buffer();
            
            float original_quantity = original.quantity;
            
            if (is_date_expired(sys->chemicals[i].expiration_date)) {
                sys->chemicals[i].status = 2;
            } else if (sys->chemicals[i].quantity < 10) {
                sys->chemicals[i].status = 1;
            } else {
                sys->chemicals[i].status = 0;
            }
            
            if (original_quantity != sys->chemicals[i].quantity) {
                char operation_type[20];
                char remarks[50];
                
                if (sys->chemicals[i].quantity > original_quantity) {
                    strcpy(operation_type, "入库");
                    snprintf(remarks, sizeof(remarks), "补货：%s", sys->chemicals[i].name);
                } else {
                    strcpy(operation_type, "领用");
                    snprintf(remarks, sizeof(remarks), "使用：%s", sys->chemicals[i].name);
                }
                
                add_record(sys, id, operation_type, 
                           fabs(sys->chemicals[i].quantity - original_quantity), 
                           remarks);
            }
            
            printf("化学品信息修改成功！\n");
            pause_screen();
            break;
        }
    }
    
    if (!found) {
        printf("未找到该化学品！\n");
        pause_screen();
    }
}

// 删除化学品
void delete_chemical(SystemData *sys) {
    char id[10];
    int found = 0;
    
    clear_screen();
    printf("===== 删除化学品 =====\n");
    printf("请输入要删除的化学品编号：");
    scanf("%s", id);
    clear_buffer();
    
    for (int i = 0; i < sys->chemical_count; i++) {
        if (strcmp(sys->chemicals[i].id, id) == 0) {
            found = 1;
            
            char remarks[50];
            snprintf(remarks, sizeof(remarks), "删除化学品：%s", sys->chemicals[i].name);
            add_record(sys, id, "删除", sys->chemicals[i].quantity, remarks);
            
            for (int j = i; j < sys->chemical_count - 1; j++) {
                sys->chemicals[j] = sys->chemicals[j + 1];
            }
            sys->chemical_count--;
            
            printf("化学品删除成功！\n");
            pause_screen();
            break;
        }
    }
    
    if (!found) {
        printf("未找到该化学品！\n");
        pause_screen();
    }
}

// 查看化学品列表（固定宽度对齐）
void view_chemicals(SystemData *sys) {
    clear_screen();
    printf("═══════════════ 化学品列表 ═══════════════\n");
    printf("┌──────┬────────────┬──────────┬──────┬──────┬────────────┬──────────┬──────────┬────────┐\n");
    printf("│ 编号 │    名称    │   类别   │ 数量 │ 单位 │  存放位置  │ 采购日期 │  有效期  │  状态  │\n");
    printf("├──────┼────────────┼──────────┼──────┼──────┼────────────┼──────────┼──────────┼────────┤\n");
    
    for (int i = 0; i < sys->chemical_count; i++) {
        char *sta = "正常";
        if(sys->chemicals[i].status == 1) sta = "待补货";
        if(sys->chemicals[i].status == 2) sta = "已过期";
        printf("│ %-4s │ %-10s │ %-8s │ %4.2f │ %-4s │ %-10s │ %-8s │ %-8s │ %-6s │\n",
               sys->chemicals[i].id,
               sys->chemicals[i].name,
               sys->chemicals[i].category,
               sys->chemicals[i].quantity,
               sys->chemicals[i].unit,
               sys->chemicals[i].storage_location,
               sys->chemicals[i].purchase_date,
               sys->chemicals[i].expiration_date,
               sta);
    }
    
    printf("└──────┴────────────┴──────────┴──────┴──────┴────────────┴──────────┴──────────┴────────┘\n");
    printf("                          总计：%d 种化学品\n", sys->chemical_count);
    pause_screen();
}

// 新增操作记录
void add_record(SystemData *sys, char *chemical_id, char *operation_type, float quantity, char *remarks) {
    if (sys->record_count >= MAX_RECORDS) {
        printf("记录数量已达上限，无法新增操作记录！\n");
        return;
    }
    
    OperationRecord new_record;
    new_record.record_id = sys->record_count + 1;
    strcpy(new_record.chemical_id, chemical_id);
    strcpy(new_record.operation_type, operation_type);
    new_record.quantity = quantity;
    strcpy(new_record.Operator, sys->users[sys->current_user_index].username);
    
    char date[11];
    get_current_date(date);
    strcpy(new_record.operation_date, date);
    
    strcpy(new_record.remarks, remarks);
    
    sys->records[sys->record_count++] = new_record;
}

// 查看操作记录
void view_records(SystemData *sys) {
    clear_screen();
    printf("═══════════════ 操作记录 ═══════════════\n");
    printf("┌────────┬──────────────┬──────────┬──────┬──────────┬──────────┬──────────────────┐\n");
    printf("│ 记录号 │ 化学品编号   │ 操作类型 │ 数量 │ 操作人员 │ 操作日期 │      备注        │\n");
    printf("├────────┼──────────────┼──────────┼──────┼──────────┼──────────┼──────────────────┤\n");
    
    for (int i = 0; i < sys->record_count; i++) {
        printf("│ %-6d │ %-12s │ %-8s │ %4.2f │ %-8s │ %-8s │ %-14s │\n",
               sys->records[i].record_id,
               sys->records[i].chemical_id,
               sys->records[i].operation_type,
               sys->records[i].quantity,
               sys->records[i].Operator,
               sys->records[i].operation_date,
               sys->records[i].remarks);
    }
    
    printf("└────────┴──────────────┴──────────┴──────┴──────────┴──────────┴──────────────────┘\n");
    printf("                        总计：%d 条记录\n", sys->record_count);
    pause_screen();
}

// 新增用户
void add_user(SystemData *sys) {
    if (sys->user_count >= 10) {
        printf("用户数量已达上限，无法新增！\n");
        pause_screen();
        return;
    }
    
    User new_user;
    
    clear_screen();
    printf("===== 新增用户 =====\n");
    
    printf("用户名：");
    scanf("%s", new_user.username);
    clear_buffer();
    
    for (int i = 0; i < sys->user_count; i++) {
        if (strcmp(sys->users[i].username, new_user.username) == 0) {
            printf("该用户名已存在！\n");
            pause_screen();
            return;
        }
    }
    
    printf("密码：");
    scanf("%s", new_user.password);
    clear_buffer();
    
    int role;
    while (1) {
        printf("角色(0-管理员, 1-普通用户)：");
        scanf("%d", &role);
        clear_buffer();
        if (role == 0 || role == 1) {
            new_user.role = role;
            break;
        } else {
            printf("无效角色，请重新选择！\n");
        }
    }
    
    sys->users[sys->user_count++] = new_user;
    
    printf("用户新增成功！\n");
    pause_screen();
}

// 删除用户
void delete_user(SystemData *sys) {
    char username[MAX_USERNAME_LENGTH];
    int found = 0;
    
    clear_screen();
    printf("===== 删除用户 =====\n");
    printf("请输入要删除的用户名：");
    scanf("%s", username);
    clear_buffer();
    
    if (strcmp(sys->users[sys->current_user_index].username, username) == 0) {
        printf("禁止删除当前登录账号！\n");
        pause_screen();
        return;
    }
    
    for (int i = 0; i < sys->user_count; i++) {
        if (strcmp(sys->users[i].username, username) == 0) {
            found = 1;
            
            for (int j = i; j < sys->user_count - 1; j++) {
                sys->users[j] = sys->users[j + 1];
            }
            sys->user_count--;
            
            printf("用户删除成功！\n");
            pause_screen();
            break;
        }
    }
    
    if (!found) {
        printf("未找到该用户！\n");
        pause_screen();
    }
}

// 查看用户列表
void view_users(SystemData *sys) {
    clear_screen();
    printf("===== 用户列表 =====\n");
    printf("%-16s %s\n", "用户名","角色");
    printf("--------------------\n");
    
    for (int i = 0; i < sys->user_count; i++) {
        printf("%-16s %s\n",
               sys->users[i].username,
               sys->users[i].role == 0 ? "管理员" : "普通用户");
    }
    
    printf("--------------------\n");
    printf("总计：%d 个用户\n", sys->user_count);
    pause_screen();
}

// 修改密码
void change_password(SystemData *sys) {
    char old_password[20];
    char new_password[20];
    char confirm_password[20];
    
    clear_screen();
    printf("===== 修改密码 =====\n");
    
    printf("输入原密码：");
    scanf("%s", old_password);
    clear_buffer();
    
    if (strcmp(old_password, sys->users[sys->current_user_index].password) != 0) {
        printf("原密码错误！\n");
        pause_screen();
        return;
    }
    
    while (1) {
        printf("输入新密码：");
        scanf("%s", new_password);
        clear_buffer();
        
        printf("再次确认新密码：");
        scanf("%s", confirm_password);
        clear_buffer();
        
        if (strcmp(new_password, confirm_password) != 0) {
            printf("两次密码不一致，请重新输入！\n");
        } else {
            break;
        }
    }
    
    strcpy(sys->users[sys->current_user_index].password, new_password);
    printf("密码修改成功！\n");
    pause_screen();
}

// 日期格式校验 YYYY-MM-DD
int validate_date(const char *date) {
    if (strlen(date) != 10) return 0;
    
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3) return 0;
    
    if (month < 1 || month > 12) return 0;
    
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        days_in_month[1] = 29;
    }
    
    if (day < 1 || day > days_in_month[month - 1]) return 0;
    
    return 1;
}

// 判断日期是否过期
int is_date_expired(const char *expiration_date) {
    char current_date[11];
    get_current_date(current_date);
    
    int exp_year, exp_month, exp_day;
    int curr_year, curr_month, curr_day;
    
    sscanf(expiration_date, "%d-%d-%d", &exp_year, &exp_month, &exp_day);
    sscanf(current_date, "%d-%d-%d", &curr_year, &curr_month, &curr_day);
    
    if (curr_year > exp_year) return 1;
    if (curr_year < exp_year) return 0;
    
    if (curr_month > exp_month) return 1;
    if (curr_month < exp_month) return 0;
    
    if (curr_day > exp_day) return 1;
    
    return 0;
}

// 获取当前系统日期
void get_current_date(char *date) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(date, sizeof(date), "%d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

// 数据保存到文件
int save_data(SystemData *sys) {
    FILE *fp;
    
    fp = fopen("chemicals.dat", "wb");
    if (fp == NULL) return 0;
    fwrite(&sys->chemical_count, sizeof(int), 1, fp);
    fwrite(sys->chemicals, sizeof(Chemical), sys->chemical_count, fp);
    fclose(fp);
    
    fp = fopen("records.dat", "wb");
    if (fp == NULL) return 0;
    fwrite(&sys->record_count, sizeof(int), 1, fp);
    fwrite(sys->records, sizeof(OperationRecord), sys->record_count, fp);
    fclose(fp);
    
    fp = fopen("users.dat", "wb");
    if (fp == NULL) return 0;
    fwrite(&sys->user_count, sizeof(int), 1, fp);
    fwrite(sys->users, sizeof(User), sys->user_count, fp);
    fclose(fp);
    
    return 1;
}

// 从文件读取数据
int load_data(SystemData *sys) {
    FILE *fp;
    
    fp = fopen("chemicals.dat", "rb");
    if (fp == NULL) return 0;
    fread(&sys->chemical_count, sizeof(int), 1, fp);
    fread(sys->chemicals, sizeof(Chemical), sys->chemical_count, fp);
    fclose(fp);
    
    fp = fopen("records.dat", "rb");
    if (fp == NULL) return 0;
    fread(&sys->record_count, sizeof(int), 1, fp);
    fread(sys->records, sizeof(OperationRecord), sys->record_count, fp);
    fclose(fp);
    
    fp = fopen("users.dat", "rb");
    if (fp == NULL) return 0;
    fread(&sys->user_count, sizeof(int), 1, fp);
    fread(sys->users, sizeof(User), sys->user_count, fp);
    fclose(fp);
    
    return 1;
}