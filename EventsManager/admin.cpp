#include "admin.h"
using namespace EventsManager;
using namespace MySqlConnector;

// ======================= Хелперы построения панели =======================

System::Windows::Forms::Label^ admin::MakeHeader(Control^ parent, String^ text) {
    Label^ l = gcnew Label();
    l->AutoSize = true;
    l->Font = gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold);
    l->Location = System::Drawing::Point(6, 244);
    l->Text = text;
    parent->Controls->Add(l);
    return l;
}
System::Windows::Forms::Label^ admin::MakeLabel(Control^ parent, String^ text, int x, int y) {
    Label^ l = gcnew Label();
    l->AutoSize = true;
    l->Location = System::Drawing::Point(x, y);
    l->Text = text;
    parent->Controls->Add(l);
    return l;
}
System::Windows::Forms::TextBox^ admin::MakeText(Control^ parent, int x, int y, int w) {
    TextBox^ t = gcnew TextBox();
    t->Location = System::Drawing::Point(x, y);
    t->Size = System::Drawing::Size(w, 20);
    parent->Controls->Add(t);
    return t;
}
System::Windows::Forms::ComboBox^ admin::MakeCombo(Control^ parent, int x, int y, int w) {
    ComboBox^ c = gcnew ComboBox();
    c->DropDownStyle = ComboBoxStyle::DropDownList;
    c->Location = System::Drawing::Point(x, y);
    c->Size = System::Drawing::Size(w, 21);
    parent->Controls->Add(c);
    return c;
}
System::Windows::Forms::Button^ admin::MakeButton(Control^ parent, String^ text, int x, int y, int w) {
    Button^ b = gcnew Button();
    b->Location = System::Drawing::Point(x, y);
    b->Size = System::Drawing::Size(w, 28);
    b->Text = text;
    b->UseVisualStyleBackColor = true;
    parent->Controls->Add(b);
    return b;
}

// ======================= Построение панелей всех вкладок =======================

System::Void admin::BuildEditors() {
    // --- Мероприятия ---
    MakeHeader(tabPage1, L"Добавить / изменить мероприятие (выберите строку для редактирования)");
    MakeLabel(tabPage1, L"Название", 6, 266);
    evName = MakeText(tabPage1, 6, 282, 200);
    MakeLabel(tabPage1, L"Дата и время", 220, 266);
    evDate = gcnew DateTimePicker();
    evDate->Format = DateTimePickerFormat::Custom;
    evDate->CustomFormat = L"dd.MM.yyyy HH:mm";
    evDate->Location = System::Drawing::Point(220, 282);
    evDate->Size = System::Drawing::Size(200, 20);
    tabPage1->Controls->Add(evDate);
    MakeLabel(tabPage1, L"Организатор", 434, 266);
    evOrg = MakeCombo(tabPage1, 434, 282, 200);
    MakeButton(tabPage1, L"Добавить новое", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::EventsAdd);
    MakeButton(tabPage1, L"Сохранить изменения", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::EventsSave);
    MakeButton(tabPage1, L"Удалить выбранное", 338, 320, 170)->Click += gcnew EventHandler(this, &admin::EventsDelete);
    MakeButton(tabPage1, L"Очистить", 514, 320, 120)->Click += gcnew EventHandler(this, &admin::EventsClear);
    dataGridView1->SelectionChanged += gcnew EventHandler(this, &admin::EventsSel);

    // --- Организаторы ---
    MakeHeader(tabPage2, L"Добавить / изменить организатора (выберите строку для редактирования)");
    MakeLabel(tabPage2, L"Название", 6, 266);
    orgName = MakeText(tabPage2, 6, 282, 200);
    MakeLabel(tabPage2, L"Контакты", 220, 266);
    orgContacts = MakeText(tabPage2, 220, 282, 250);
    MakeButton(tabPage2, L"Добавить нового", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::OrgAdd);
    MakeButton(tabPage2, L"Сохранить изменения", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::OrgSave);
    MakeButton(tabPage2, L"Удалить выбранного", 338, 320, 170)->Click += gcnew EventHandler(this, &admin::OrgDelete);
    MakeButton(tabPage2, L"Очистить", 514, 320, 120)->Click += gcnew EventHandler(this, &admin::OrgClear);
    dataGridView2->SelectionChanged += gcnew EventHandler(this, &admin::OrgSel);

    // --- Участники ---
    MakeHeader(tabPage3, L"Добавить / изменить участника (выберите строку для редактирования)");
    MakeLabel(tabPage3, L"Имя", 6, 266);
    partName = MakeText(tabPage3, 6, 282, 200);
    MakeLabel(tabPage3, L"Роль участия", 220, 266);
    partRole = MakeText(tabPage3, 220, 282, 200);
    MakeButton(tabPage3, L"Добавить нового", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::PartAdd);
    MakeButton(tabPage3, L"Сохранить изменения", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::PartSave);
    MakeButton(tabPage3, L"Удалить выбранного", 338, 320, 170)->Click += gcnew EventHandler(this, &admin::PartDelete);
    MakeButton(tabPage3, L"Очистить", 514, 320, 120)->Click += gcnew EventHandler(this, &admin::PartClear);
    dataGridView3->SelectionChanged += gcnew EventHandler(this, &admin::PartSel);

    // --- Павильоны ---
    MakeHeader(tabPage4, L"Добавить / изменить павильон (выберите строку для редактирования)");
    MakeLabel(tabPage4, L"Название", 6, 266);
    stallName = MakeText(tabPage4, 6, 282, 200);
    MakeLabel(tabPage4, L"Расположение", 220, 266);
    stallLoc = MakeText(tabPage4, 220, 282, 200);
    MakeLabel(tabPage4, L"Мероприятие", 434, 266);
    stallEvent = MakeCombo(tabPage4, 434, 282, 200);
    MakeButton(tabPage4, L"Добавить новый", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::StallAdd);
    MakeButton(tabPage4, L"Сохранить изменения", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::StallSave);
    MakeButton(tabPage4, L"Удалить выбранный", 338, 320, 170)->Click += gcnew EventHandler(this, &admin::StallDelete);
    MakeButton(tabPage4, L"Очистить", 514, 320, 120)->Click += gcnew EventHandler(this, &admin::StallClear);
    dataGridView4->SelectionChanged += gcnew EventHandler(this, &admin::StallSel);

    // --- Волонтёры ---
    MakeHeader(tabPage5, L"Добавить / изменить волонтёра (выберите строку для редактирования)");
    MakeLabel(tabPage5, L"Имя", 6, 266);
    volName = MakeText(tabPage5, 6, 282, 200);
    MakeLabel(tabPage5, L"Обязанности", 220, 266);
    volDuties = MakeText(tabPage5, 220, 282, 200);
    MakeLabel(tabPage5, L"Мероприятие", 434, 266);
    volEvent = MakeCombo(tabPage5, 434, 282, 200);
    MakeButton(tabPage5, L"Добавить нового", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::VolAdd);
    MakeButton(tabPage5, L"Сохранить изменения", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::VolSave);
    MakeButton(tabPage5, L"Удалить выбранного", 338, 320, 170)->Click += gcnew EventHandler(this, &admin::VolDelete);
    MakeButton(tabPage5, L"Очистить", 514, 320, 120)->Click += gcnew EventHandler(this, &admin::VolClear);
    dataGridView5->SelectionChanged += gcnew EventHandler(this, &admin::VolSel);

    // --- Материалы ---
    MakeHeader(tabPage6, L"Добавить / изменить материал (выберите строку для редактирования)");
    MakeLabel(tabPage6, L"Название", 6, 266);
    supName = MakeText(tabPage6, 6, 282, 200);
    MakeLabel(tabPage6, L"Количество", 220, 266);
    supQty = MakeText(tabPage6, 220, 282, 200);
    MakeLabel(tabPage6, L"Павильон", 434, 266);
    supStall = MakeCombo(tabPage6, 434, 282, 200);
    MakeButton(tabPage6, L"Добавить новый", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::SupAdd);
    MakeButton(tabPage6, L"Сохранить изменения", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::SupSave);
    MakeButton(tabPage6, L"Удалить выбранный", 338, 320, 170)->Click += gcnew EventHandler(this, &admin::SupDelete);
    MakeButton(tabPage6, L"Очистить", 514, 320, 120)->Click += gcnew EventHandler(this, &admin::SupClear);
    dataGridView6->SelectionChanged += gcnew EventHandler(this, &admin::SupSel);

    // --- Пользователи ---
    MakeHeader(tabPage7, L"Добавить / изменить пользователя (выберите строку для редактирования)");
    MakeLabel(tabPage7, L"Логин", 6, 266);
    usrLogin = MakeText(tabPage7, 6, 282, 118);
    MakeLabel(tabPage7, L"Пароль", 132, 266);
    usrPass = MakeText(tabPage7, 132, 282, 118);
    MakeLabel(tabPage7, L"ФИО", 258, 266);
    usrFullName = MakeText(tabPage7, 258, 282, 118);
    MakeLabel(tabPage7, L"Email", 384, 266);
    usrEmail = MakeText(tabPage7, 384, 282, 124);
    MakeLabel(tabPage7, L"Роль", 516, 266);
    usrRole = MakeCombo(tabPage7, 516, 282, 100);
    usrRole->Items->Add(L"user");
    usrRole->Items->Add(L"admin");
    MakeButton(tabPage7, L"Добавить нового", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::UserAdd);
    MakeButton(tabPage7, L"Сохранить изменения", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::UserSave);
    MakeButton(tabPage7, L"Удалить выбранного", 338, 320, 170)->Click += gcnew EventHandler(this, &admin::UserDelete);
    MakeButton(tabPage7, L"Очистить", 514, 320, 120)->Click += gcnew EventHandler(this, &admin::UserClear);
    dataGridView7->SelectionChanged += gcnew EventHandler(this, &admin::UserSel);

    // --- Участия (EventParticipants): связь мероприятие <-> участник ---
    MakeHeader(tabPage8, L"Назначить участника на мероприятие (выберите строку, чтобы удалить связь)");
    MakeLabel(tabPage8, L"Мероприятие", 6, 266);
    epEvent = MakeCombo(tabPage8, 6, 282, 250);
    MakeLabel(tabPage8, L"Участник", 270, 266);
    epParticipant = MakeCombo(tabPage8, 270, 282, 250);
    MakeButton(tabPage8, L"Назначить", 6, 320, 150)->Click += gcnew EventHandler(this, &admin::EpAdd);
    MakeButton(tabPage8, L"Удалить связь", 162, 320, 170)->Click += gcnew EventHandler(this, &admin::EpDelete);
    MakeButton(tabPage8, L"Очистить", 338, 320, 120)->Click += gcnew EventHandler(this, &admin::EpClear);
    dataGridView8->SelectionChanged += gcnew EventHandler(this, &admin::EpSel);
}

// ======================= Общие операции =======================

System::Void admin::LoadGrid(DataGridView^ grid, String^ sql) {
    MySqlConnection^ con = gcnew MySqlConnection(GetConnectionString());
    try {
        MySqlDataAdapter^ ad = gcnew MySqlDataAdapter(sql, con);
        DataTable^ t = gcnew DataTable();
        ad->Fill(t);
        grid->DataSource = t;
        grid->ClearSelection();
    } catch (Exception^ ex) {
        MessageBox::Show(L"Ошибка загрузки: " + ex->Message);
    } finally {
        delete con; // гарантированно закрываем соединение
    }
}

System::Void admin::FillCombo(ComboBox^ cb, String^ sql, String^ display, String^ valueMember) {
    MySqlConnection^ con = gcnew MySqlConnection(GetConnectionString());
    try {
        MySqlDataAdapter^ ad = gcnew MySqlDataAdapter(sql, con);
        DataTable^ t = gcnew DataTable();
        ad->Fill(t);
        cb->DisplayMember = display;
        cb->ValueMember = valueMember;
        cb->DataSource = t;
        cb->SelectedIndex = -1;
    } catch (Exception^ ex) {
        MessageBox::Show(L"Ошибка загрузки списка: " + ex->Message);
    } finally {
        delete con;
    }
}

bool admin::RunNonQuery(MySqlCommand^ cmd) {
    MySqlConnection^ con = gcnew MySqlConnection(GetConnectionString());
    try {
        cmd->Connection = con;
        con->Open();
        cmd->ExecuteNonQuery();
        return true;
    } catch (MySqlException^ ex) {
        if (ex->Number == 1062)
            MessageBox::Show(L"Запись с таким уникальным значением уже существует.", L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Warning);
        else
            MessageBox::Show(L"Ошибка базы данных:\n" + ex->Message, L"Ошибка",
                MessageBoxButtons::OK, MessageBoxIcon::Error);
        return false;
    } catch (Exception^ ex) {
        MessageBox::Show(L"Ошибка:\n" + ex->Message, L"Ошибка",
            MessageBoxButtons::OK, MessageBoxIcon::Error);
        return false;
    } finally {
        delete cmd; // освобождаем команду и соединение в любом исходе
        delete con;
    }
}

System::String^ admin::CellText(DataGridViewRow^ row, String^ col) {
    Object^ v = row->Cells[col]->Value;
    return (v == nullptr) ? String::Empty : v->ToString();
}

// Скрыть колонку грида (например, сырой FK id), если она есть - текст-название показываем вместо неё.
System::Void admin::HideColumn(DataGridView^ grid, String^ col) {
    if (grid->Columns->Contains(col)) grid->Columns[col]->Visible = false;
}

// Сколько в системе администраторов. При ошибке возвращаем 99 (не блокируем операцию).
int admin::CountAdmins() {
    MySqlConnection^ con = gcnew MySqlConnection(GetConnectionString());
    try {
        con->Open();
        MySqlCommand^ cmd = gcnew MySqlCommand("SELECT COUNT(*) FROM Users WHERE role = 'admin';", con);
        return Convert::ToInt32(cmd->ExecuteScalar());
    } catch (Exception^) {
        return 99;
    } finally {
        delete con;
    }
}

// Перезагрузка данных каждой вкладки (+ заполнение связанных списков) и сброс панели.
System::Void admin::ReloadEvents() {
    FillCombo(evOrg, "SELECT organizer_id, organizer_name FROM Organizers ORDER BY organizer_name", "organizer_name", "organizer_id");
    LoadGrid(dataGridView1, "SELECT e.event_id, e.event_name, e.event_date, e.organizer_id, o.organizer_name AS Организатор "
        "FROM Events e JOIN Organizers o ON e.organizer_id = o.organizer_id ORDER BY e.event_id");
    HideColumn(dataGridView1, "organizer_id");
    EventsClear(nullptr, nullptr);
}
System::Void admin::ReloadOrganizers() {
    LoadGrid(dataGridView2, "SELECT * FROM Organizers");
    OrgClear(nullptr, nullptr);
}
System::Void admin::ReloadParticipants() {
    LoadGrid(dataGridView3, "SELECT * FROM Participants");
    PartClear(nullptr, nullptr);
}
System::Void admin::ReloadStalls() {
    FillCombo(stallEvent, "SELECT event_id, event_name FROM Events ORDER BY event_name", "event_name", "event_id");
    LoadGrid(dataGridView4, "SELECT s.stall_id, s.stall_name, s.booth_location, s.event_id, ev.event_name AS Мероприятие "
        "FROM Stalls s JOIN Events ev ON s.event_id = ev.event_id ORDER BY s.stall_id");
    HideColumn(dataGridView4, "event_id");
    StallClear(nullptr, nullptr);
}
System::Void admin::ReloadVolunteers() {
    FillCombo(volEvent, "SELECT event_id, event_name FROM Events ORDER BY event_name", "event_name", "event_id");
    LoadGrid(dataGridView5, "SELECT v.volunteer_id, v.volunteer_name, v.duties, v.event_id, ev.event_name AS Мероприятие "
        "FROM Volunteers v JOIN Events ev ON v.event_id = ev.event_id ORDER BY v.volunteer_id");
    HideColumn(dataGridView5, "event_id");
    VolClear(nullptr, nullptr);
}
System::Void admin::ReloadSupplies() {
    FillCombo(supStall, "SELECT stall_id, stall_name FROM Stalls ORDER BY stall_name", "stall_name", "stall_id");
    LoadGrid(dataGridView6, "SELECT sp.supply_id, sp.supply_name, sp.quantity_available, sp.stall_id, st.stall_name AS Павильон "
        "FROM Supplies sp JOIN Stalls st ON sp.stall_id = st.stall_id ORDER BY sp.supply_id");
    HideColumn(dataGridView6, "stall_id");
    SupClear(nullptr, nullptr);
}
System::Void admin::ReloadUsers() {
    LoadGrid(dataGridView7, "SELECT * FROM Users");
    UserClear(nullptr, nullptr);
}
System::Void admin::ReloadEp() {
    FillCombo(epEvent, "SELECT event_id, event_name FROM Events ORDER BY event_name", "event_name", "event_id");
    FillCombo(epParticipant, "SELECT participant_id, participant_name FROM Participants ORDER BY participant_name", "participant_name", "participant_id");
    LoadGrid(dataGridView8, "SELECT ep.event_id, ev.event_name AS Мероприятие, ep.participant_id, p.participant_name AS Участник "
        "FROM EventParticipants ep "
        "JOIN Events ev ON ep.event_id = ev.event_id "
        "JOIN Participants p ON ep.participant_id = p.participant_id "
        "ORDER BY ev.event_name, p.participant_name");
    HideColumn(dataGridView8, "event_id");
    HideColumn(dataGridView8, "participant_id");
    EpClear(nullptr, nullptr);
}

// Переключение вкладки: грузим данные по объекту страницы (не по индексу), чтобы порядок вкладок можно было менять свободно.
System::Void admin::tabControl1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
    TabPage^ p = tabControl1->SelectedTab;
    if (p == tabPage1) ReloadEvents();
    else if (p == tabPage2) ReloadOrganizers();
    else if (p == tabPage3) ReloadParticipants();
    else if (p == tabPage8) ReloadEp();
    else if (p == tabPage5) ReloadVolunteers();
    else if (p == tabPage4) ReloadStalls();
    else if (p == tabPage6) ReloadSupplies();
    else if (p == tabPage7) ReloadUsers();
}
System::Void admin::button22_Click(System::Object^ sender, System::EventArgs^ e) {
    this->LogoutRequested = true; // вернуться к форме входа для смены пользователя
    this->Close();
}

// ======================= Мероприятия =======================
System::Void admin::EventsSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView1->Columns->Contains("event_name")) return;
    if (dataGridView1->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView1->SelectedRows[0];
    evName->Text = CellText(r, "event_name");
    Object^ d = r->Cells["event_date"]->Value;
    if (d != nullptr && d != DBNull::Value) evDate->Value = (DateTime)d;
    Object^ o = r->Cells["organizer_id"]->Value;
    if (o != nullptr) evOrg->SelectedValue = o;
}
System::Void admin::EventsClear(System::Object^ sender, System::EventArgs^ e) {
    evName->Clear();
    evOrg->SelectedIndex = -1;
    dataGridView1->ClearSelection();
}
System::Void admin::EventsAdd(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(evName->Text) || evOrg->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите название и организатора.", L"Мероприятие", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO Events (event_name, event_date, organizer_id) VALUES (@n, @d, @o);");
    cmd->Parameters->AddWithValue("@n", evName->Text);
    cmd->Parameters->AddWithValue("@d", evDate->Value);
    cmd->Parameters->AddWithValue("@o", evOrg->SelectedValue);
    if (RunNonQuery(cmd)) ReloadEvents();
}
System::Void admin::EventsSave(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView1->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите мероприятие в таблице.", L"Мероприятие", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(evName->Text) || evOrg->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите название и организатора.", L"Мероприятие", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView1->SelectedRows[0]->Cells["event_id"]->Value;
    MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE Events SET event_name=@n, event_date=@d, organizer_id=@o WHERE event_id=@id;");
    cmd->Parameters->AddWithValue("@n", evName->Text);
    cmd->Parameters->AddWithValue("@d", evDate->Value);
    cmd->Parameters->AddWithValue("@o", evOrg->SelectedValue);
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadEvents();
}
System::Void admin::EventsDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView1->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите мероприятие в таблице.", L"Удаление", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView1->SelectedRows[0]->Cells["event_id"]->Value;
    if (MessageBox::Show(L"Удалить мероприятие? Каскадно удалятся его павильоны, волонтёры и участия.",
        L"Удаление", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM Events WHERE event_id=@id;");
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadEvents();
}

// ======================= Организаторы =======================
System::Void admin::OrgSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView2->Columns->Contains("organizer_name")) return;
    if (dataGridView2->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView2->SelectedRows[0];
    orgName->Text = CellText(r, "organizer_name");
    orgContacts->Text = CellText(r, "contacts");
}
System::Void admin::OrgClear(System::Object^ sender, System::EventArgs^ e) {
    orgName->Clear();
    orgContacts->Clear();
    dataGridView2->ClearSelection();
}
System::Void admin::OrgAdd(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(orgName->Text)) {
        MessageBox::Show(L"Укажите название организатора.", L"Организатор", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO Organizers (organizer_name, contacts) VALUES (@n, @c);");
    cmd->Parameters->AddWithValue("@n", orgName->Text);
    cmd->Parameters->AddWithValue("@c", orgContacts->Text);
    if (RunNonQuery(cmd)) ReloadOrganizers();
}
System::Void admin::OrgSave(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView2->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите организатора в таблице.", L"Организатор", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(orgName->Text)) {
        MessageBox::Show(L"Укажите название организатора.", L"Организатор", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView2->SelectedRows[0]->Cells["organizer_id"]->Value;
    MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE Organizers SET organizer_name=@n, contacts=@c WHERE organizer_id=@id;");
    cmd->Parameters->AddWithValue("@n", orgName->Text);
    cmd->Parameters->AddWithValue("@c", orgContacts->Text);
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadOrganizers();
}
System::Void admin::OrgDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView2->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите организатора в таблице.", L"Удаление", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView2->SelectedRows[0]->Cells["organizer_id"]->Value;
    if (MessageBox::Show(L"Удалить организатора? Каскадно удалятся его мероприятия и всё, что к ним привязано.",
        L"Удаление", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM Organizers WHERE organizer_id=@id;");
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadOrganizers();
}

// ======================= Участники =======================
System::Void admin::PartSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView3->Columns->Contains("participant_name")) return;
    if (dataGridView3->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView3->SelectedRows[0];
    partName->Text = CellText(r, "participant_name");
    partRole->Text = CellText(r, "participation_role");
}
System::Void admin::PartClear(System::Object^ sender, System::EventArgs^ e) {
    partName->Clear();
    partRole->Clear();
    dataGridView3->ClearSelection();
}
System::Void admin::PartAdd(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(partName->Text)) {
        MessageBox::Show(L"Укажите имя участника.", L"Участник", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO Participants (participant_name, participation_role) VALUES (@n, @r);");
    cmd->Parameters->AddWithValue("@n", partName->Text);
    cmd->Parameters->AddWithValue("@r", partRole->Text);
    if (RunNonQuery(cmd)) ReloadParticipants();
}
System::Void admin::PartSave(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView3->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите участника в таблице.", L"Участник", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(partName->Text)) {
        MessageBox::Show(L"Укажите имя участника.", L"Участник", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView3->SelectedRows[0]->Cells["participant_id"]->Value;
    MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE Participants SET participant_name=@n, participation_role=@r WHERE participant_id=@id;");
    cmd->Parameters->AddWithValue("@n", partName->Text);
    cmd->Parameters->AddWithValue("@r", partRole->Text);
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadParticipants();
}
System::Void admin::PartDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView3->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите участника в таблице.", L"Удаление", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView3->SelectedRows[0]->Cells["participant_id"]->Value;
    if (MessageBox::Show(L"Удалить участника? Его участия в мероприятиях будут удалены.",
        L"Удаление", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM Participants WHERE participant_id=@id;");
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadParticipants();
}

// ======================= Павильоны =======================
System::Void admin::StallSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView4->Columns->Contains("stall_name")) return;
    if (dataGridView4->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView4->SelectedRows[0];
    stallName->Text = CellText(r, "stall_name");
    stallLoc->Text = CellText(r, "booth_location");
    Object^ ev = r->Cells["event_id"]->Value;
    if (ev != nullptr) stallEvent->SelectedValue = ev;
}
System::Void admin::StallClear(System::Object^ sender, System::EventArgs^ e) {
    stallName->Clear();
    stallLoc->Clear();
    stallEvent->SelectedIndex = -1;
    dataGridView4->ClearSelection();
}
System::Void admin::StallAdd(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(stallName->Text) || stallEvent->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите название и мероприятие.", L"Павильон", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO Stalls (stall_name, booth_location, event_id) VALUES (@n, @l, @ev);");
    cmd->Parameters->AddWithValue("@n", stallName->Text);
    cmd->Parameters->AddWithValue("@l", stallLoc->Text);
    cmd->Parameters->AddWithValue("@ev", stallEvent->SelectedValue);
    if (RunNonQuery(cmd)) ReloadStalls();
}
System::Void admin::StallSave(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView4->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите павильон в таблице.", L"Павильон", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(stallName->Text) || stallEvent->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите название и мероприятие.", L"Павильон", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView4->SelectedRows[0]->Cells["stall_id"]->Value;
    MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE Stalls SET stall_name=@n, booth_location=@l, event_id=@ev WHERE stall_id=@id;");
    cmd->Parameters->AddWithValue("@n", stallName->Text);
    cmd->Parameters->AddWithValue("@l", stallLoc->Text);
    cmd->Parameters->AddWithValue("@ev", stallEvent->SelectedValue);
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadStalls();
}
System::Void admin::StallDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView4->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите павильон в таблице.", L"Удаление", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView4->SelectedRows[0]->Cells["stall_id"]->Value;
    if (MessageBox::Show(L"Удалить павильон? Каскадно удалятся его материалы.",
        L"Удаление", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM Stalls WHERE stall_id=@id;");
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadStalls();
}

// ======================= Волонтёры =======================
System::Void admin::VolSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView5->Columns->Contains("volunteer_name")) return;
    if (dataGridView5->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView5->SelectedRows[0];
    volName->Text = CellText(r, "volunteer_name");
    volDuties->Text = CellText(r, "duties");
    Object^ ev = r->Cells["event_id"]->Value;
    if (ev != nullptr) volEvent->SelectedValue = ev;
}
System::Void admin::VolClear(System::Object^ sender, System::EventArgs^ e) {
    volName->Clear();
    volDuties->Clear();
    volEvent->SelectedIndex = -1;
    dataGridView5->ClearSelection();
}
System::Void admin::VolAdd(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(volName->Text) || volEvent->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите имя и мероприятие.", L"Волонтёр", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO Volunteers (volunteer_name, duties, event_id) VALUES (@n, @d, @ev);");
    cmd->Parameters->AddWithValue("@n", volName->Text);
    cmd->Parameters->AddWithValue("@d", volDuties->Text);
    cmd->Parameters->AddWithValue("@ev", volEvent->SelectedValue);
    if (RunNonQuery(cmd)) ReloadVolunteers();
}
System::Void admin::VolSave(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView5->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите волонтёра в таблице.", L"Волонтёр", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(volName->Text) || volEvent->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите имя и мероприятие.", L"Волонтёр", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView5->SelectedRows[0]->Cells["volunteer_id"]->Value;
    MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE Volunteers SET volunteer_name=@n, duties=@d, event_id=@ev WHERE volunteer_id=@id;");
    cmd->Parameters->AddWithValue("@n", volName->Text);
    cmd->Parameters->AddWithValue("@d", volDuties->Text);
    cmd->Parameters->AddWithValue("@ev", volEvent->SelectedValue);
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadVolunteers();
}
System::Void admin::VolDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView5->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите волонтёра в таблице.", L"Удаление", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView5->SelectedRows[0]->Cells["volunteer_id"]->Value;
    if (MessageBox::Show(L"Удалить волонтёра?",
        L"Удаление", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM Volunteers WHERE volunteer_id=@id;");
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadVolunteers();
}

// ======================= Материалы =======================
System::Void admin::SupSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView6->Columns->Contains("supply_name")) return;
    if (dataGridView6->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView6->SelectedRows[0];
    supName->Text = CellText(r, "supply_name");
    supQty->Text = CellText(r, "quantity_available");
    Object^ st = r->Cells["stall_id"]->Value;
    if (st != nullptr) supStall->SelectedValue = st;
}
System::Void admin::SupClear(System::Object^ sender, System::EventArgs^ e) {
    supName->Clear();
    supQty->Clear();
    supStall->SelectedIndex = -1;
    dataGridView6->ClearSelection();
}
System::Void admin::SupAdd(System::Object^ sender, System::EventArgs^ e) {
    int qty;
    if (String::IsNullOrWhiteSpace(supName->Text) || supStall->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите название и павильон.", L"Материал", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (!Int32::TryParse(supQty->Text, qty)) {
        MessageBox::Show(L"Количество должно быть целым числом.", L"Материал", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO Supplies (supply_name, quantity_available, stall_id) VALUES (@n, @q, @st);");
    cmd->Parameters->AddWithValue("@n", supName->Text);
    cmd->Parameters->AddWithValue("@q", qty);
    cmd->Parameters->AddWithValue("@st", supStall->SelectedValue);
    if (RunNonQuery(cmd)) ReloadSupplies();
}
System::Void admin::SupSave(System::Object^ sender, System::EventArgs^ e) {
    int qty;
    if (dataGridView6->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите материал в таблице.", L"Материал", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(supName->Text) || supStall->SelectedValue == nullptr) {
        MessageBox::Show(L"Укажите название и павильон.", L"Материал", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (!Int32::TryParse(supQty->Text, qty)) {
        MessageBox::Show(L"Количество должно быть целым числом.", L"Материал", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView6->SelectedRows[0]->Cells["supply_id"]->Value;
    MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE Supplies SET supply_name=@n, quantity_available=@q, stall_id=@st WHERE supply_id=@id;");
    cmd->Parameters->AddWithValue("@n", supName->Text);
    cmd->Parameters->AddWithValue("@q", qty);
    cmd->Parameters->AddWithValue("@st", supStall->SelectedValue);
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadSupplies();
}
System::Void admin::SupDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView6->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите материал в таблице.", L"Удаление", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = dataGridView6->SelectedRows[0]->Cells["supply_id"]->Value;
    if (MessageBox::Show(L"Удалить материал?",
        L"Удаление", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM Supplies WHERE supply_id=@id;");
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadSupplies();
}

// ======================= Пользователи =======================
System::Void admin::UserSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView7->Columns->Contains("username")) return;
    if (dataGridView7->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView7->SelectedRows[0];
    usrLogin->Text = CellText(r, "username");
    usrPass->Text = CellText(r, "password");
    usrFullName->Text = CellText(r, "full_name");
    usrEmail->Text = CellText(r, "email");
    Object^ role = r->Cells["role"]->Value;
    usrRole->SelectedItem = (role == nullptr) ? nullptr : role->ToString();
}
System::Void admin::UserClear(System::Object^ sender, System::EventArgs^ e) {
    usrLogin->Clear();
    usrPass->Clear();
    usrFullName->Clear();
    usrEmail->Clear();
    usrRole->SelectedIndex = -1;
    dataGridView7->ClearSelection();
}
System::Void admin::UserAdd(System::Object^ sender, System::EventArgs^ e) {
    if (String::IsNullOrWhiteSpace(usrLogin->Text) || String::IsNullOrWhiteSpace(usrPass->Text) || usrRole->SelectedItem == nullptr) {
        MessageBox::Show(L"Укажите логин, пароль и роль.", L"Пользователь", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO Users (username, password, role, full_name, email) VALUES (@u, @p, @r, @fn, @em);");
    cmd->Parameters->AddWithValue("@u", usrLogin->Text);
    cmd->Parameters->AddWithValue("@p", usrPass->Text);
    cmd->Parameters->AddWithValue("@r", usrRole->SelectedItem->ToString());
    cmd->Parameters->AddWithValue("@fn", usrFullName->Text);
    cmd->Parameters->AddWithValue("@em", usrEmail->Text);
    if (RunNonQuery(cmd)) ReloadUsers();
}
System::Void admin::UserSave(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView7->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите пользователя в таблице.", L"Пользователь", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (String::IsNullOrWhiteSpace(usrLogin->Text) || String::IsNullOrWhiteSpace(usrPass->Text) || usrRole->SelectedItem == nullptr) {
        MessageBox::Show(L"Укажите логин, пароль и роль.", L"Пользователь", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    DataGridViewRow^ row = dataGridView7->SelectedRows[0];
    String^ curRole = CellText(row, "role");
    String^ newRole = usrRole->SelectedItem->ToString();
    if (curRole == "admin" && newRole != "admin" && CountAdmins() <= 1) {
        MessageBox::Show(L"Нельзя снять роль администратора с последнего администратора.", L"Изменение",
            MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    Object^ id = row->Cells["user_id"]->Value;
    MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE Users SET username=@u, password=@p, role=@r, full_name=@fn, email=@em WHERE user_id=@id;");
    cmd->Parameters->AddWithValue("@u", usrLogin->Text);
    cmd->Parameters->AddWithValue("@p", usrPass->Text);
    cmd->Parameters->AddWithValue("@r", usrRole->SelectedItem->ToString());
    cmd->Parameters->AddWithValue("@fn", usrFullName->Text);
    cmd->Parameters->AddWithValue("@em", usrEmail->Text);
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadUsers();
}
System::Void admin::UserDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView7->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите пользователя в таблице.", L"Удаление", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    DataGridViewRow^ row = dataGridView7->SelectedRows[0];
    String^ name = CellText(row, "username");
    String^ roleSel = CellText(row, "role");
    Object^ id = row->Cells["user_id"]->Value;
    if (CurrentUser != nullptr && name == CurrentUser) {
        MessageBox::Show(L"Нельзя удалить пользователя, под которым вы вошли.", L"Удаление",
            MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (roleSel == "admin" && CountAdmins() <= 1) {
        MessageBox::Show(L"Нельзя удалить последнего администратора.", L"Удаление",
            MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    if (MessageBox::Show(L"Удалить пользователя \"" + name + L"\"?",
        L"Удаление", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM Users WHERE user_id=@id;");
    cmd->Parameters->AddWithValue("@id", id);
    if (RunNonQuery(cmd)) ReloadUsers();
}

// ======================= Участия (EventParticipants) =======================
System::Void admin::EpSel(System::Object^ sender, System::EventArgs^ e) {
    if (!dataGridView8->Columns->Contains("event_id")) return;
    if (dataGridView8->SelectedRows->Count == 0) return;
    DataGridViewRow^ r = dataGridView8->SelectedRows[0];
    Object^ ev = r->Cells["event_id"]->Value;
    Object^ p = r->Cells["participant_id"]->Value;
    if (ev != nullptr) epEvent->SelectedValue = ev;
    if (p != nullptr) epParticipant->SelectedValue = p;
}
System::Void admin::EpClear(System::Object^ sender, System::EventArgs^ e) {
    epEvent->SelectedIndex = -1;
    epParticipant->SelectedIndex = -1;
    dataGridView8->ClearSelection();
}
System::Void admin::EpAdd(System::Object^ sender, System::EventArgs^ e) {
    if (epEvent->SelectedValue == nullptr || epParticipant->SelectedValue == nullptr) {
        MessageBox::Show(L"Выберите мероприятие и участника.", L"Участие",
            MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    MySqlCommand^ cmd = gcnew MySqlCommand("INSERT INTO EventParticipants (event_id, participant_id) VALUES (@e, @p);");
    cmd->Parameters->AddWithValue("@e", epEvent->SelectedValue);
    cmd->Parameters->AddWithValue("@p", epParticipant->SelectedValue);
    if (RunNonQuery(cmd)) ReloadEp();
}
System::Void admin::EpDelete(System::Object^ sender, System::EventArgs^ e) {
    if (dataGridView8->SelectedRows->Count == 0) {
        MessageBox::Show(L"Выберите связь в таблице.", L"Удаление",
            MessageBoxButtons::OK, MessageBoxIcon::Warning);
        return;
    }
    DataGridViewRow^ r = dataGridView8->SelectedRows[0];
    Object^ ev = r->Cells["event_id"]->Value;
    Object^ p = r->Cells["participant_id"]->Value;
    if (MessageBox::Show(L"Удалить связь участника с мероприятием?", L"Удаление",
        MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) return;
    MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM EventParticipants WHERE event_id=@e AND participant_id=@p;");
    cmd->Parameters->AddWithValue("@e", ev);
    cmd->Parameters->AddWithValue("@p", p);
    if (RunNonQuery(cmd)) ReloadEp();
}
