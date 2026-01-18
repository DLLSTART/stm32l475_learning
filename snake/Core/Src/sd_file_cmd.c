#include "sd_file_cmd.h"
#include "sd_card.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*********************************************************************************
 * 文件说明: SD卡文件命令处理实现
 * 创建时间: 2026-01-18
 *********************************************************************************/

static u8 sd_initialized = 0;
static u8 sd_buffer[512];  // 扇区缓冲区

/**
 * @brief  SD卡文件命令初始化
 * @param  void
 * @return void
 */
void SD_File_Cmd_Init(void)
{
    printf("\r\n");
    printf("========================================\r\n");
    printf("[SD_CMD] SD Card File Command System\r\n");
    printf("========================================\r\n");
    printf("[SD_CMD] Type 'help' for command list\r\n");
    printf("========================================\r\n\r\n");
}

/**
 * @brief  显示帮助信息
 * @param  void
 * @return void
 */
static void show_help(void)
{
    printf("\r\n=== SD Card Commands ===\r\n");
    printf("sd init           - Initialize SD card\r\n");
    printf("sd info           - Show SD card information\r\n");
    printf("sd read <sector>  - Read sector (hex or dec)\r\n");
    printf("sd write <sector> - Write test data to sector\r\n");
    printf("sd scan <start> <count> - Scan sectors\r\n");
    printf("help              - Show this help\r\n");
    printf("========================\r\n\r\n");
}

/**
 * @brief  初始化SD卡
 * @param  void
 * @return void
 */
static void cmd_sd_init(void)
{
    printf("[SD_CMD] Initializing SD card...\r\n");
    u8 res = SD_Init();
    
    if (res == 0) {
        sd_initialized = 1;
        printf("[SD_CMD] SD card initialized successfully!\r\n");
        
        // 显示卡类型
        printf("[SD_CMD] Card Type: ");
        switch (SD_Type) {
            case SD_TYPE_V1:
                printf("SD V1.x\r\n");
                break;
            case SD_TYPE_V2:
                printf("SD V2.0\r\n");
                break;
            case SD_TYPE_V2HC:
                printf("SD V2.0 HC\r\n");
                break;
            case SD_TYPE_MMC:
                printf("MMC\r\n");
                break;
            default:
                printf("Unknown\r\n");
                break;
        }
    } else {
        sd_initialized = 0;
        printf("[SD_CMD] SD card initialization FAILED! Error: %d\r\n", res);
    }
}

/**
 * @brief  显示SD卡信息
 * @param  void
 * @return void
 */
static void cmd_sd_info(void)
{
    if (!sd_initialized) {
        printf("[SD_CMD] Error: SD card not initialized. Run 'sd init' first.\r\n");
        return;
    }
    
    u32 sector_count = SD_GetSectorCount();
    u32 capacity_mb = (sector_count / 2) / 1024;  // 每扇区512字节
    
    printf("[SD_CMD] === SD Card Information ===\r\n");
    printf("[SD_CMD] Total Sectors: %lu (0x%08lX)\r\n", sector_count, sector_count);
    printf("[SD_CMD] Capacity: %lu MB\r\n", capacity_mb);
    printf("[SD_CMD] Sector Size: 512 bytes\r\n");
    printf("[SD_CMD] ================================\r\n");
}

/**
 * @brief  读取扇区
 * @param  sector: 扇区号
 * @return void
 */
static void cmd_sd_read(u32 sector)
{
    if (!sd_initialized) {
        printf("[SD_CMD] Error: SD card not initialized. Run 'sd init' first.\r\n");
        return;
    }
    
    printf("[SD_CMD] Reading sector %lu (0x%08lX)...\r\n", sector, sector);
    
    u8 res = SD_ReadDisk(sd_buffer, sector, 1);
    
    if (res == 0) {
        printf("[SD_CMD] Sector data (first 256 bytes):\r\n");
        
        // 以16进制显示前256字节
        for (u16 i = 0; i < 256; i++) {
            if (i % 16 == 0) {
                printf("%04X: ", i);
            }
            printf("%02X ", sd_buffer[i]);
            if ((i + 1) % 16 == 0) {
                printf("\r\n");
            }
        }
        printf("\r\n[SD_CMD] Read completed successfully.\r\n");
    } else {
        printf("[SD_CMD] Read FAILED! Error: %d\r\n", res);
    }
}

/**
 * @brief  写入测试数据到扇区
 * @param  sector: 扇区号
 * @return void
 */
static void cmd_sd_write(u32 sector)
{
    if (!sd_initialized) {
        printf("[SD_CMD] Error: SD card not initialized. Run 'sd init' first.\r\n");
        return;
    }
    
    printf("[SD_CMD] Writing test data to sector %lu (0x%08lX)...\r\n", sector, sector);
    
    // 填充测试数据
    for (u16 i = 0; i < 512; i++) {
        sd_buffer[i] = (u8)(i * 3);  // 简单的测试模式
    }
    
    u8 res = SD_WriteDisk(sd_buffer, sector, 1);
    
    if (res == 0) {
        printf("[SD_CMD] Write completed successfully.\r\n");
        printf("[SD_CMD] Verifying write...\r\n");
        
        // 回读验证
        u8 verify_buffer[512];
        res = SD_ReadDisk(verify_buffer, sector, 1);
        
        if (res == 0) {
            u8 verify_ok = 1;
            for (u16 i = 0; i < 512; i++) {
                if (verify_buffer[i] != sd_buffer[i]) {
                    verify_ok = 0;
                    printf("[SD_CMD] Verify FAILED at offset %d: wrote 0x%02X, read 0x%02X\r\n",
                           i, sd_buffer[i], verify_buffer[i]);
                    break;
                }
            }
            
            if (verify_ok) {
                printf("[SD_CMD] Verify OK!\r\n");
            }
        } else {
            printf("[SD_CMD] Verify read FAILED! Error: %d\r\n", res);
        }
    } else {
        printf("[SD_CMD] Write FAILED! Error: %d\r\n", res);
    }
}

/**
 * @brief  扫描扇区
 * @param  start: 起始扇区
 * @param  count: 扇区数量
 * @return void
 */
static void cmd_sd_scan(u32 start, u32 count)
{
    if (!sd_initialized) {
        printf("[SD_CMD] Error: SD card not initialized. Run 'sd init' first.\r\n");
        return;
    }
    
    printf("[SD_CMD] Scanning %lu sectors starting from %lu...\r\n", count, start);
    
    for (u32 i = 0; i < count; i++) {
        u32 sector = start + i;
        u8 res = SD_ReadDisk(sd_buffer, sector, 1);
        
        if (res == 0) {
            // 检查扇区是否为空（全0xFF）
            u8 is_empty = 1;
            u8 is_zero = 1;
            
            for (u16 j = 0; j < 512; j++) {
                if (sd_buffer[j] != 0xFF) is_empty = 0;
                if (sd_buffer[j] != 0x00) is_zero = 0;
            }
            
            printf("[SD_CMD] Sector %lu: ", sector);
            if (is_empty) {
                printf("EMPTY (all 0xFF)\r\n");
            } else if (is_zero) {
                printf("ZERO (all 0x00)\r\n");
            } else {
                printf("DATA (first bytes: %02X %02X %02X %02X)\r\n",
                       sd_buffer[0], sd_buffer[1], sd_buffer[2], sd_buffer[3]);
            }
        } else {
            printf("[SD_CMD] Sector %lu: READ ERROR %d\r\n", sector, res);
        }
    }
    
    printf("[SD_CMD] Scan completed.\r\n");
}

/**
 * @brief  处理命令行
 * @param  cmd_line: 命令行字符串
 * @return void
 */
void SD_File_Cmd_Process(const char* cmd_line)
{
    if (cmd_line == NULL || strlen(cmd_line) == 0) {
        return;
    }
    
    // 复制命令行以便解析
    char cmd_buffer[128];
    strncpy(cmd_buffer, cmd_line, sizeof(cmd_buffer) - 1);
    cmd_buffer[sizeof(cmd_buffer) - 1] = '\0';
    
    // 移除换行符
    char *newline = strchr(cmd_buffer, '\r');
    if (newline) *newline = '\0';
    newline = strchr(cmd_buffer, '\n');
    if (newline) *newline = '\0';
    
    // 解析命令
    char *token = strtok(cmd_buffer, " ");
    if (token == NULL) return;
    
    if (strcmp(token, "help") == 0) {
        show_help();
    }
    else if (strcmp(token, "sd") == 0) {
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("[SD_CMD] Error: sd command requires parameter\r\n");
            return;
        }
        
        if (strcmp(token, "init") == 0) {
            cmd_sd_init();
        }
        else if (strcmp(token, "info") == 0) {
            cmd_sd_info();
        }
        else if (strcmp(token, "read") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("[SD_CMD] Error: read requires sector number\r\n");
                return;
            }
            u32 sector = strtoul(token, NULL, 0);  // 支持十进制和0x开头的十六进制
            cmd_sd_read(sector);
        }
        else if (strcmp(token, "write") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("[SD_CMD] Error: write requires sector number\r\n");
                return;
            }
            u32 sector = strtoul(token, NULL, 0);
            cmd_sd_write(sector);
        }
        else if (strcmp(token, "scan") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("[SD_CMD] Error: scan requires start sector\r\n");
                return;
            }
            u32 start = strtoul(token, NULL, 0);
            
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("[SD_CMD] Error: scan requires count\r\n");
                return;
            }
            u32 count = strtoul(token, NULL, 0);
            
            cmd_sd_scan(start, count);
        }
        else {
            printf("[SD_CMD] Error: unknown sd subcommand '%s'\r\n", token);
        }
    }
    else {
        printf("[SD_CMD] Error: unknown command '%s'. Type 'help' for help.\r\n", token);
    }
}
