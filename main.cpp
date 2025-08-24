// Отключаем ненужные компоненты Windows для уменьшения конфликтов
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>
#include "resource.h"

import std;
using namespace std;

/*
* Процедура обработки сообщений диалогового окна
*/
INT_PTR CALLBACK DialogProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_INITDIALOG: // Сообщение инициализации диалога
        // Устанавливаем текст по умолчанию для поля ввода:
        SetDlgItemText(hwnd, IDC_EDIT_BOX, L"Введите текст здесь");
        return TRUE; // Возвращаем TRUE для установки фокуса

    case WM_COMMAND: // Сообщение от элементов управления
    {
        // Извлекаем идентификатор команды и код уведомления
        int wmId = LOWORD(wParam);
        int wmEvent = HIWORD(wParam);

        // Обрабатываем все команды в одном месте через switch-case
        switch (wmId) {
        case IDOK: // Нажата кнопка OK
            MessageBox(hwnd, L"OK Button Clicked", L"Info", MB_OK);
            //EndDialog(hwnd, TRUE);
            return TRUE;

        case IDCANCEL: // Нажата кнопка Cancel
            EndDialog(hwnd, FALSE);
            return TRUE;

        case IDC_BTN_GET_DATA: // Нажата наша кнопка
            if (wmEvent == BN_CLICKED) {
                WCHAR text[256] = { 0 };
                if (GetDlgItemText(hwnd, IDC_EDIT_BOX, text, 256) > 0) {
                    MessageBox(hwnd, text, L"Текст", MB_OK);
                }
                else {
                    MessageBox(hwnd, L"Поле пустое!", L"Внимание", MB_OK | MB_ICONINFORMATION);
                }
                return TRUE;
            }
            break;

        case IDC_BTN_CLEAR: // Новая кнопка очистки
            if (wmEvent == BN_CLICKED) {
                SetDlgItemText(hwnd, IDC_EDIT_BOX, L""); // Очищаем поле ввода
                return TRUE;
            }
            break;
            // Здесь можно добавить обработку других элементов управления
        }
        break;
    }

    case WM_CLOSE: // Закрытие окна (крестик)
        EndDialog(hwnd, 0);
        return TRUE;
    }

    return FALSE; // Сообщение не обработано
}

// Точка входа в программу 
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    // Подавляем предупреждения о неиспользуемых параметрах
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    INT_PTR r = DialogBox(hInstance, MAKEINTRESOURCE(IDD_DIALOG1), NULL, DialogProc);
    if (r == -1) {
        MessageBox(NULL, L"DialogBox failed", L"Error", MB_OK | MB_ICONERROR);
    }

    return 0;
}

