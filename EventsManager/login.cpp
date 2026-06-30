#include "login.h"
#include "auth.h"
#include "database.h"
using namespace EventsManager;
using namespace MySqlConnector;

System::Void login::buttonLogin_Click(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(textBoxLogin->Text) || String::IsNullOrWhiteSpace(textBoxPassword->Text)) {
        MessageBox::Show(L"Введите логин и пароль.", L"Вход",
            MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }

    // Проверяем учётные данные по таблице Users и получаем роль.
    String^ role;
    MySqlConnection^ con = gcnew MySqlConnection(GetConnectionString());
    try {
        con->Open();
        MySqlCommand^ cmd = gcnew MySqlCommand(
            "SELECT role FROM Users WHERE username = @username AND password = @password", con);
        cmd->Parameters->AddWithValue("@username", textBoxLogin->Text);
        cmd->Parameters->AddWithValue("@password", textBoxPassword->Text);
        Object^ result = cmd->ExecuteScalar();

        if (result == nullptr) {
            MessageBox::Show(L"Неверный логин или пароль.", L"Вход",
                MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        role = result->ToString();
    } catch (Exception^ ex) {
        MessageBox::Show(L"Ошибка подключения к базе данных.\n" + ex->Message, L"Ошибка",
            MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    } finally {
        delete con;
    }

    // Отдаём роль и логин наружу и закрываем диалог - главное окно запустит main.
    this->AuthRole = role;
    this->AuthUsername = textBoxLogin->Text;
    this->DialogResult = System::Windows::Forms::DialogResult::OK;
    this->Close();
}

System::Void login::linkRegister_LinkClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e) {
    EventsManager::auth^ reg = gcnew EventsManager::auth();
    if (reg->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
        if (!String::IsNullOrEmpty(reg->RegisteredLogin)) {
            textBoxLogin->Text = reg->RegisteredLogin;
            textBoxPassword->Focus();
        }
    }
}
