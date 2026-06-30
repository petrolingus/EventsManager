#include "login.h"
#include "admin.h"
#include "usermain.h"

using namespace System;
using namespace EventsManager;

[STAThread]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // Цикл "вход -> работа -> выход к входу". Вход показываем модально, затем по роли
    // запускаем главное окно. Если из окна нажали "Выйти" (LogoutRequested), возвращаемся
    // к форме входа для смены пользователя; закрытие окна крестиком завершает приложение.
    bool relogin = true;
    while (relogin)
    {
        relogin = false;
        login^ loginForm = gcnew login();
        if (loginForm->ShowDialog() != System::Windows::Forms::DialogResult::OK)
            break;

        if (loginForm->AuthRole == "admin") {
            admin^ adminForm = gcnew admin();
            adminForm->CurrentUser = loginForm->AuthUsername;
            Application::Run(adminForm);
            relogin = adminForm->LogoutRequested;
        } else {
            usermain^ userForm = gcnew usermain();
            userForm->CurrentUser = loginForm->AuthUsername;
            Application::Run(userForm);
            relogin = userForm->LogoutRequested;
        }
    }
    return 0;
}
