#include "usermain.h"
#include "database.h"
#using <System.IO.Compression.dll>
using namespace EventsManager;
using namespace MySqlConnector;

// --- вспомогательное для генерации .xlsx (Office Open XML, через ZIP) ---

// Буква столбца по индексу: 0 -> A, 1 -> B, ...
static System::String^ XlsxCol(int idx) {
    System::String^ s = "";
    idx++;
    while (idx > 0) {
        int rem = (idx - 1) % 26;
        s = (System::Convert::ToChar('A' + rem)).ToString() + s;
        idx = (idx - 1) / 26;
    }
    return s;
}
// Экранирование текста для XML.
static System::String^ XmlEsc(System::String^ s) {
    if (s == nullptr) return "";
    return s->Replace("&", "&amp;")->Replace("<", "&lt;")->Replace(">", "&gt;");
}
// Записать текстовую часть в ZIP-архив (UTF-8 без BOM).
static void WriteZipEntry(System::IO::Compression::ZipArchive^ zip, System::String^ name, System::String^ content) {
    System::IO::Compression::ZipArchiveEntry^ entry = zip->CreateEntry(name);
    System::IO::StreamWriter^ w = gcnew System::IO::StreamWriter(entry->Open(), gcnew System::Text::UTF8Encoding(false));
    try { w->Write(content); } finally { w->Close(); }
}

// Многотабличные (JOIN) представления для просмотра - названия вместо id.
System::String^ usermain::ViewQuery(int index) {
    switch (index) {
    case 0: return "SELECT e.event_name AS Мероприятие, e.event_date AS Дата, o.organizer_name AS Организатор "
        "FROM Events e JOIN Organizers o ON e.organizer_id = o.organizer_id ORDER BY e.event_date";
    case 1: return "SELECT organizer_name AS Организатор, contacts AS Контакты FROM Organizers ORDER BY organizer_name";
    case 2: return "SELECT ev.event_name AS Мероприятие, p.participant_name AS Участник, p.participation_role AS Роль "
        "FROM EventParticipants ep "
        "JOIN Events ev ON ep.event_id = ev.event_id "
        "JOIN Participants p ON ep.participant_id = p.participant_id "
        "ORDER BY ev.event_name, p.participant_name";
    case 3: return "SELECT s.stall_name AS Павильон, s.booth_location AS Расположение, ev.event_name AS Мероприятие "
        "FROM Stalls s JOIN Events ev ON s.event_id = ev.event_id ORDER BY ev.event_name";
    case 4: return "SELECT v.volunteer_name AS Волонтёр, v.duties AS Обязанности, ev.event_name AS Мероприятие "
        "FROM Volunteers v JOIN Events ev ON v.event_id = ev.event_id ORDER BY ev.event_name";
    case 5: return "SELECT sp.supply_name AS Материал, sp.quantity_available AS Количество, st.stall_name AS Павильон "
        "FROM Supplies sp JOIN Stalls st ON sp.stall_id = st.stall_id ORDER BY st.stall_name";
    default: return "";
    }
}

System::Void usermain::usermain_Load(System::Object^ sender, System::EventArgs^ e) {
    labelUser->Text = L"Пользователь: " + (String::IsNullOrEmpty(CurrentUser) ? L"гость" : CurrentUser);
    comboBox1->Items->Clear();
    comboBox1->Items->Add(L"Мероприятия");
    comboBox1->Items->Add(L"Организаторы");
    comboBox1->Items->Add(L"Участники по мероприятиям");
    comboBox1->Items->Add(L"Павильоны");
    comboBox1->Items->Add(L"Волонтёры");
    comboBox1->Items->Add(L"Материалы");
    comboBox1->SelectedIndex = 0; // вызовет SelectedIndexChanged -> загрузка
}

// Загрузить выбранный раздел в память и показать (с учётом текущего поиска).
System::Void usermain::LoadCurrentView() {
    int idx = comboBox1->SelectedIndex;
    if (idx < 0) return;
    MySqlConnection^ con = gcnew MySqlConnection(GetConnectionString());
    try {
        MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(ViewQuery(idx), con);
        fullTable = gcnew DataTable();
        adapter->Fill(fullTable);
        ApplyFilter();
    } catch (Exception^ ex) {
        MessageBox::Show(L"Ошибка загрузки: " + ex->Message, L"Ошибка",
            MessageBoxButtons::OK, MessageBoxIcon::Error);
    } finally {
        delete con;
    }
}

// Фильтрация по подстроке во всех колонках (на стороне клиента, без повторного запроса).
System::Void usermain::ApplyFilter() {
    if (fullTable == nullptr) return;
    DataView^ dv = fullTable->DefaultView;
    String^ text = textBoxSearch->Text->Trim();
    if (String::IsNullOrEmpty(text)) {
        dv->RowFilter = "";
    } else {
        String^ esc = text->Replace("'", "''");
        System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
        for each (DataColumn^ c in fullTable->Columns) {
            if (sb->Length > 0) sb->Append(" OR ");
            sb->Append("CONVERT([" + c->ColumnName + "], 'System.String') LIKE '%" + esc + "%'");
        }
        dv->RowFilter = sb->ToString();
    }
    dataGridView1->DataSource = dv;
}

System::Void usermain::comboBox1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
    LoadCurrentView();
}
System::Void usermain::textBoxSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
    ApplyFilter();
}
System::Void usermain::buttonReset_Click(System::Object^ sender, System::EventArgs^ e) {
    textBoxSearch->Clear(); // TextChanged сам применит пустой фильтр
}
System::Void usermain::button2_Click(System::Object^ sender, System::EventArgs^ e) {
    this->LogoutRequested = true; // вернуться к форме входа для смены пользователя
    this->Close();
}

// Экспорт текущей таблицы (с учётом поиска) в настоящий файл .xlsx.
// Формат Office Open XML: ZIP-контейнер с XML-частями, собирается без сторонних библиотек.
System::Void usermain::buttonExcel_Click(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView1->DataSource == nullptr || dataGridView1->Rows->Count == 0) {
        MessageBox::Show(L"Нет данных для экспорта.", L"Экспорт",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
        return;
    }
    SaveFileDialog^ dlg = gcnew SaveFileDialog();
    dlg->Filter = L"Книга Excel (*.xlsx)|*.xlsx";
    dlg->FileName = L"Экспорт.xlsx";
    if (dlg->ShowDialog() != System::Windows::Forms::DialogResult::OK) return;

    try {
        // Содержимое листа: строки и ячейки как инлайновые строки (t="inlineStr").
        System::Text::StringBuilder^ sd = gcnew System::Text::StringBuilder();
        sd->Append("<row r=\"1\">");
        int ci = 0;
        for (int c = 0; c < dataGridView1->Columns->Count; c++) {
            if (!dataGridView1->Columns[c]->Visible) continue;
            sd->Append("<c r=\"" + XlsxCol(ci) + "1\" t=\"inlineStr\"><is><t xml:space=\"preserve\">"
                + XmlEsc(dataGridView1->Columns[c]->HeaderText) + "</t></is></c>");
            ci++;
        }
        sd->Append("</row>");
        int rowNum = 2;
        for (int r = 0; r < dataGridView1->Rows->Count; r++) {
            if (dataGridView1->Rows[r]->IsNewRow) continue;
            sd->Append("<row r=\"" + rowNum.ToString() + "\">");
            ci = 0;
            for (int c = 0; c < dataGridView1->Columns->Count; c++) {
                if (!dataGridView1->Columns[c]->Visible) continue;
                Object^ v = dataGridView1->Rows[r]->Cells[c]->Value;
                String^ txt = (v == nullptr) ? "" : v->ToString();
                sd->Append("<c r=\"" + XlsxCol(ci) + rowNum.ToString() + "\" t=\"inlineStr\"><is><t xml:space=\"preserve\">"
                    + XmlEsc(txt) + "</t></is></c>");
                ci++;
            }
            sd->Append("</row>");
            rowNum++;
        }

        String^ sheetXml = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
            "<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\"><sheetData>"
            + sd->ToString() + "</sheetData></worksheet>";
        String^ contentTypes = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
            "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
            "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
            "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
            "<Override PartName=\"/xl/workbook.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\"/>"
            "<Override PartName=\"/xl/worksheets/sheet1.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\"/>"
            "</Types>";
        String^ rootRels = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
            "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
            "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" Target=\"xl/workbook.xml\"/>"
            "</Relationships>";
        String^ workbookXml = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
            "<workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\">"
            "<sheets><sheet name=\"Данные\" sheetId=\"1\" r:id=\"rId1\"/></sheets></workbook>";
        String^ wbRels = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
            "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
            "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\" Target=\"worksheets/sheet1.xml\"/>"
            "</Relationships>";

        if (System::IO::File::Exists(dlg->FileName)) System::IO::File::Delete(dlg->FileName);
        System::IO::FileStream^ fs = gcnew System::IO::FileStream(dlg->FileName, System::IO::FileMode::Create);
        try {
            System::IO::Compression::ZipArchive^ zip = gcnew System::IO::Compression::ZipArchive(fs, System::IO::Compression::ZipArchiveMode::Create);
            try {
                WriteZipEntry(zip, "[Content_Types].xml", contentTypes);
                WriteZipEntry(zip, "_rels/.rels", rootRels);
                WriteZipEntry(zip, "xl/workbook.xml", workbookXml);
                WriteZipEntry(zip, "xl/_rels/workbook.xml.rels", wbRels);
                WriteZipEntry(zip, "xl/worksheets/sheet1.xml", sheetXml);
            } finally {
                delete zip; // запись центрального каталога ZIP
            }
        } finally {
            delete fs;
        }
        MessageBox::Show(L"Данные экспортированы в файл:\n" + dlg->FileName, L"Экспорт",
            MessageBoxButtons::OK, MessageBoxIcon::Information);
    } catch (Exception^ ex) {
        MessageBox::Show(L"Не удалось экспортировать.\n" + ex->Message, L"Ошибка",
            MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
}
