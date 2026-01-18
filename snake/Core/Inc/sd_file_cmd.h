#ifndef __SD_FILE_CMD_H
#define __SD_FILE_CMD_H

#include "sys.h"

/*********************************************************************************
 * 文件说明: SD卡文件命令处理接口（简化版，直接操作扇区）
 * 创建时间: 2026-01-18
 * 
 * 命令列表:
 * - sd init        : 初始化SD卡
 * - sd info        : 显示SD卡信息
 * - sd read <sect> : 读取指定扇区
 * - sd write <sect>: 写入测试数据到指定扇区
 * - help           : 显示帮助信息
 *********************************************************************************/

void SD_File_Cmd_Init(void);
void SD_File_Cmd_Process(const char* cmd_line);

#endif /* __SD_FILE_CMD_H */
