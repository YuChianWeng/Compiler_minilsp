#!/bin/bash

# =================設定區=================
EXEC="./final_project"           # 你的執行檔名稱
INPUT_DIR="public_test_data"     # 輸入檔資料夾
OUTPUT_DIR="test_results"        # 輸出結果存檔資料夾
# =======================================

# 1. 檢查執行檔是否存在
if [ ! -f "$EXEC" ]; then
    echo "錯誤: 找不到執行檔 $EXEC"
    echo "請先執行 'make' 或 'g++ ... -o final_project' 編譯程式。"
    exit 1
fi

# 2. 建立存放結果的資料夾
mkdir -p "$OUTPUT_DIR"
echo "測試結果將儲存於: $OUTPUT_DIR/"
echo "========================================"

# 3. 迴圈讀取資料夾內所有 .lsp 檔案並排序
for input_file in $(ls $INPUT_DIR/*.lsp | sort); do
    # 取得檔名 (例如: 01_1)
    filename=$(basename "$input_file" .lsp)
    output_file="$OUTPUT_DIR/${filename}_out.txt"

    echo "正在測試: $input_file"
    
    # 4. 執行程式
    # < "$input_file" : 將 .lsp 檔內容導入 stdin
    # > "$output_file" : 將 stdout 存入檔案
    # 2>&1             : 將 stderr (錯誤訊息) 也一併導入檔案，這樣 Syntax Error 才會被存下來
    $EXEC < "$input_file" > "$output_file" 2>&1

    # 5. 印出該次測試的輸出內容到螢幕方便即時查看
    cat "$output_file"
    
    echo "\n----------------------------------------"
done

echo "所有測試結束！"