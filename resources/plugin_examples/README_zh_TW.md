# Phrozen Orca 外掛教學

外掛是一個 Python 檔（`.py`）。它可以替 Phrozen Orca 增加功能。
這個資料夾有兩個範例。

| 檔案 | 類型 | 作用 |
|---|---|---|
| `phrozen_plate_info.py` | `script` | 顯示每個物件的尺寸與三角形數量。不修改任何內容 |
| `phrozen_gcode_stamp.py` | `slicing-pipeline` | 匯出 G-code 時加入一行註解 |

## 安裝

1. 開啟外掛視窗。
2. 按「Install local plugin」。
3. 選擇 `.py` 檔。選檔視窗會先開啟這個範例資料夾。
4. 閱讀安全警告，再按確認。

只安裝你信任的來源。外掛在你的電腦上執行程式碼。

## 執行、停用、移除

- `script` 類型：在外掛視窗按執行。
- `slicing-pipeline` 類型：切片或匯出時自動執行。
- 關閉開關，外掛就停用。
- 在外掛視窗選擇移除，外掛就刪除。

## 會改變列印結果的外掛

`slicing-pipeline` 外掛會改變切片結果或 G-code。
Phrozen Orca 在啟用前顯示專屬警告。你選「No」，外掛就不啟用。

**匯出後的修改不會出現在預覽。** 列印前請用文字編輯器檢查 G-code。

## 權限

外掛讀寫檔案、使用網路或啟動其他程式時，Phrozen Orca 會先詢問你。
你可以在外掛視窗查看並移除已同意的權限。

## 寫自己的外掛

1. 複製一個範例，改成新檔名。
2. 修改檔案開頭的 `name`、`description`、`version` 與 `type`。
3. 修改 `get_name()` 的名稱。
4. 在 `execute()` 寫你的功能。
5. 用 `orca.ExecutionResult.success("訊息")` 回報結果。
6. 重新安裝，然後測試。

檔案開頭 `# /// script` 到 `# ///` 是外掛資訊。請保留這個格式。
