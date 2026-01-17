#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
数据库参数导出到CSV工具 (Python版本)
Export Parameters from SQLite Database to CSV
"""

import sqlite3
import csv
import os
import sys
import io
from pathlib import Path

# 设置Windows控制台输出编码
if sys.platform == 'win32':
    sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8')
    sys.stderr = io.TextIOWrapper(sys.stderr.buffer, encoding='utf-8')

# 数据类型映射
# VType: 0=开关量, 1=整型, 2=浮点型
# RType: 0=有符号, 1=无符号 (仅对整型有效)
#
# 组合映射规则:
#   VType=0 → 开关量
#   VType=1 + RType=0 → 整型-16位有符号
#   VType=1 + RType=1 → 整型-16位无符号
#   VType=2 → 浮点型

def get_data_type(vtype, rtype=None):
    """
    根据VType和RType获取数据类型名称

    Args:
        vtype: VType字段值 (0=开关量, 1=整型, 2=浮点型)
        rtype: RType字段值 (0=有符号, 1=无符号)

    Returns:
        str: 数据类型名称
    """
    vtype_int = int(vtype) if vtype is not None else 1

    if vtype_int == 0:
        return '开关量'
    elif vtype_int == 2:
        return '浮点型'
    elif vtype_int == 1:
        # 整型需要根据RType判断有符号还是无符号
        if rtype is not None:
            rtype_int = int(rtype)
            if rtype_int == 0:
                return '整型-16位有符号'
            else:
                return '整型-16位无符号'
        else:
            # 如果没有RType字段，默认为无符号
            return '整型-16位无符号'
    else:
        return '整型-16位无符号'

def find_database():
    """自动查找数据库文件"""
    possible_paths = [
        'Data.db'
    ]

    for path in possible_paths:
        if os.path.exists(path):
            return path

    return None

def export_database_to_csv(db_path, output_csv='参数列表_Python导出.CSV'):
    """
    从SQLite数据库导出参数到CSV文件

    Args:
        db_path: 数据库文件路径
        output_csv: 输出CSV文件路径

    Returns:
        bool: 导出是否成功
    """
    try:
        # 连接数据库
        print(f"正在连接数据库: {db_path}")
        conn = sqlite3.connect(db_path)
        cursor = conn.cursor()

        # 创建CSV文件
        print(f"正在创建CSV文件: {output_csv}")
        with open(output_csv, 'w', newline='', encoding='utf-8-sig') as csvfile:
            writer = csv.writer(csvfile)

            # 写入标题行（添加参数组类型列）
            writer.writerow(['序号', '参数组类型', '参数组名', '参数名称', '小数位', '数据类型', '单位', '描述'])

            # 查询所有网络组
            print("\n开始导出参数组...")
            cursor.execute("""
                SELECT NetNo, NetName, Net
                FROM NetG
                ORDER BY Net, NetNo
            """)

            net_groups = cursor.fetchall()
            if not net_groups:
                print("警告: 未找到任何网络组数据")
                return False

            serial_no = 1
            total_params = 0
            group_count = 0

            # 检查RType字段是否存在
            cursor.execute("PRAGMA table_info(NetData)")
            columns = [column[1] for column in cursor.fetchall()]
            has_rtype = 'RType' in columns

            # 遍历每个网络组
            for net_no, net_name, net_type in net_groups:
                print(f"\n正在导出参数组: [{net_type}] {net_no:02d}-{net_name}")

                # 根据RType字段是否存在选择不同的查询
                if has_rtype:
                    cursor.execute("""
                        SELECT VName, Bit, VType, RType, Unit, Desc
                        FROM NetData
                        WHERE NetID = ? AND Net = ?
                        ORDER BY No
                    """, (net_no, net_type))
                else:
                    cursor.execute("""
                        SELECT VName, Bit, VType, Unit, Desc
                        FROM NetData
                        WHERE NetID = ? AND Net = ?
                        ORDER BY No
                    """, (net_no, net_type))

                params = cursor.fetchall()
                param_count = 0

                # 写入参数
                for row in params:
                    if has_rtype:
                        vname, bit, vtype, rtype, unit, desc = row
                        data_type = get_data_type(vtype, rtype)
                    else:
                        vname, bit, vtype, unit, desc = row
                        data_type = get_data_type(vtype, None)

                    # 写入CSV行（添加参数组类型）
                    writer.writerow([
                        serial_no,
                        f'CONV.{net_type}',  # 参数组类型（CONV.A, CONV.B, CONV.C等）
                        net_name,
                        vname,
                        bit or '0',
                        data_type,
                        unit or '',
                        desc or ''
                    ])

                    serial_no += 1
                    param_count += 1
                    total_params += 1

                if param_count > 0:
                    print(f"  [+] 导出了 {param_count} 个参数")
                    group_count += 1
                else:
                    print(f"  [-] 该组无参数")

            print("\n" + "=" * 50)
            print("导出完成！")
            print(f"参数组数量: {group_count}")
            print(f"参数总数: {total_params}")
            print(f"输出文件: {os.path.abspath(output_csv)}")
            print("=" * 50)

        conn.close()
        return True

    except sqlite3.Error as e:
        print(f"\n[数据库错误] {e}")
        return False
    except Exception as e:
        print(f"\n[导出失败] {e}")
        return False

def main():
    """主函数"""
    print("=" * 50)
    print("  数据库参数导出工具 (Python版)")
    print("  Export Parameters to CSV")
    print("=" * 50)
    print()

    # 检查命令行参数
    if len(sys.argv) > 1:
        db_path = sys.argv[1]
    else:
        # 自动查找数据库
        print("正在查找数据库文件...")
        db_path = find_database()

        if not db_path:
            print("\n[错误] 未找到数据库文件！")
            print("\n请将数据库文件放在以下位置之一：")
            print("  - Base/OTM.db")
            print("  - Base/Xviewer.db")
            print("  - Data/OTM.db")
            print("\n或者使用命令: python export_db_to_csv.py <数据库路径>")
            return 1

    # 检查数据库文件是否存在
    if not os.path.exists(db_path):
        print(f"\n[错误] 数据库文件不存在: {db_path}")
        return 1

    print(f"[成功] 找到数据库: {db_path}")
    print()

    # 执行导出
    output_csv = '参数列表_Python导出.CSV'
    if export_database_to_csv(db_path, output_csv):
        print("\n[成功] 导出成功！")

        # 移动文件到目标目录
        target_dir = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'src', 'build', 'Xview_bin')
        if not os.path.exists(target_dir):
            os.makedirs(target_dir)
            print(f"\n[创建] 创建目标目录: {target_dir}")

        target_path = os.path.join(target_dir, '参数列表.CSV')
        import shutil
        shutil.copy2(output_csv, target_path)
        print(f"\n[移动] 文件已复制到: {target_path}")

        print("\n使用说明：")
        print("  1. 导出的文件名为: 参数列表_Python导出.CSV")
        print("  2. 已自动复制到: src/build/Xview_bin/参数列表.CSV")
        print("  3. 程序启动时将自动加载")
        return 0
    else:
        print("\n[失败] 导出失败！")
        return 1

if __name__ == '__main__':
    sys.exit(main())
