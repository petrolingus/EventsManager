#include "auth.h"
#include "database.h"
using namespace EventsManager;
using namespace MySqlConnector;

System::Void auth::buttonRegister_Click(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(textBoxFullName->Text) ||
        String::IsNullOrWhiteSpace(textBoxEmail->Text) ||
        String::IsNullOrWhiteSpace(textBoxLogin->Text) ||
        String::IsNullOrWhiteSpace(textBoxPassword->Text)) {
        MessageBox::Show(L"Заполните все поля.", L"Регистрация",
            MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }

    // Создаём учётную запись пользователя (роль по умолчанию - user).
    MySqlConnection^ con = gcnew MySqlConnection(GetConnectionString());
    try {
        con->Open();
        MySqlCommand^ cmd = gcnew MySqlCommand(
            "INSERT INTO Users (username, password, role, full_name, email) "
            "VALUES (@username, @password, 'user', @full_name, @email);", con);
        cmd->Parameters->AddWithValue("@username", textBoxLogin->Text);
        cmd->Parameters->AddWithValue("@password", textBoxPassword->Text);
        cmd->Parameters->AddWithValue("@full_name", textBoxFullName->Text);
        cmd->Parameters->AddWithValue("@email", textBoxEmail->Text);
        cmd->ExecuteNonQuery();
    } catch (MySqlException^ ex) {
        if (ex->Number == 1062) { // нарушение UNIQUE по username
            MessageBox::Show(L"Пользователь с таким логином уже существует.", L"Регистрация",
                MessageBoxButtons::OK, MessageBoxIcon::Warning);
        } else {
            MessageBox::Show(L"Не удалось зарегистрироваться.\n" + ex->Message, L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
        return;
    } catch (Exception^ ex) {
        MessageBox::Show(L"Не удалось зарегистрироваться.\n" + ex->Message, L"Ошибка",
            MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    } finally {
        delete con;
    }

    this->RegisteredLogin = textBoxLogin->Text;
    MessageBox::Show(L"Регистрация прошла успешно! Теперь войдите под своим логином.", L"Готово",
        MessageBoxButtons::OK, MessageBoxIcon::Information);
    this->DialogResult = System::Windows::Forms::DialogResult::OK;
    this->Close();
}

System::Void auth::buttonBack_Click(System::Object^ sender, System::EventArgs^ e) {
    this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
    this->Close();
}
