namespace Wind;

sealed partial class Editor
{
    void OpenSoldiers()
    {
        if (!grid.EndEdit()) return;
        if (model.Changes != 0) { Error("먼저 표의 변경 사항을 저장하거나 실행 취소하세요."); return; }
        if (mod.Length == 0) OpenMod();
        if (mod.Length == 0) return;
        try
        {
            using var dialog = new SoldierWindow(new SoldierBook(mod));
            if (dialog.ShowDialog(this) == DialogResult.OK)
                LoadFiles(mod, save, fix, current?.Group ?? "", current?.Title ?? "");
        }
        catch (Exception ex) { Error(ex.Message); }
    }

    internal sealed class SoldierWindow : WindWindow
    {
        static readonly string[] Types = ["경보병","중보병","정예보병","만병","경기병","중기병","정예기병","유목기병","궁병","노병","정예궁병","연노병"];
        readonly SoldierBook book;
        readonly ListBox rows = new() { Dock = DockStyle.Fill, IntegralHeight = false };
        readonly ListBox skills = new() { Dock = DockStyle.Fill, IntegralHeight = false };
        readonly TextBox name = new() { MaxLength = 6 }, description = new() { MaxLength = 80 };
        readonly TextBox search = new() { PlaceholderText = "기법명 또는 계통 검색" };
        readonly TextBox intro = new() { MaxLength = 100, PlaceholderText = "일반 기법은 비워 두면 원래 소개가 표시됩니다." };
        readonly WindCombo basis = new() { DropDownStyle = ComboBoxStyle.DropDownList };
        readonly WindCombo model = new() { DropDownStyle = ComboBoxStyle.DropDownList };
        readonly NumericUpDown attack = Stat(1), defense = Stat(1), cost = Stat(0);
        readonly Label preview = Note(""), related = Note("");
        readonly Button add, link;
        string[] visible = [];
        bool binding, dirty;
        int Index => rows.SelectedIndex;
        string? Key => skills.SelectedIndex is int i && i >= 0 && i < visible.Length ? visible[i] : null;
        static NumericUpDown Stat(int min) => new() { Minimum = min, Maximum = 255 };
        static Label Note(string text) => new() { Text = text, TextAlign = ContentAlignment.MiddleLeft, Dock = DockStyle.Fill, AutoEllipsis = true };
        static TableLayoutPanel Section(string heading, params (int height, Control control)[] parts)
        {
            var layout = new TableLayoutPanel { Dock = DockStyle.Fill, ColumnCount = 1, RowCount = parts.Length + 1,
                Padding = new Padding(12), Margin = new Padding(6), Name = "surface", BackColor = PanelColor };
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 46));
            var label = Note(heading);
            label.Font = Face(12, true);
            label.Name = "accent";
            layout.Controls.Add(label, 0, 0);
            int row = 1;
            foreach (var (height, child) in parts)
            {
                layout.RowStyles.Add(height == 0 ? new RowStyle(SizeType.Percent, 100) : new RowStyle(SizeType.Absolute, height));
                child.Dock = DockStyle.Fill;
                layout.Controls.Add(child, 0, row++);
            }
            return layout;
        }

        static Control FieldRow(string title, Control input)
        {
            var panel = new Panel();
            var label = Note(title);
            label.Dock = DockStyle.Left;
            label.Width = 110;
            input.Dock = DockStyle.Fill;
            panel.Controls.AddRange([input, label]);
            return panel;
        }

        internal SoldierWindow(SoldierBook book)
        {
            this.book = book;
            Text = "풍운 에디터    ·    병종과 해금 기법";
            Font = Face(10);
            StartPosition = FormStartPosition.CenterParent;
            AutoScaleMode = AutoScaleMode.Dpi;
            AutoScaleDimensions = new SizeF(96,96);
            MinimumSize = new Size(1030, 695);
            Size = new Size(1250, 775);
            var body = new TableLayoutPanel { Dock = DockStyle.Fill, Padding = new Padding(10), ColumnCount = 3, RowCount = 1 };
            foreach (int width in new[] { 20, 39, 41 }) body.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, width));
            body.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
            add = ActionButton("병종 추가", 140, () => {
                var row = book.Add();
                dirty = true;
                rows.SelectedIndex = rows.Items.Add(RowName(row.Id - 21));
                name.SelectAll();
                name.Focus();
            }, true);
            link = ActionButton("이 기법에 연결", 180, Toggle, true);
            body.Controls.Add(Section("풍운 병종", (0, rows), (88, Note("저장한 번호는 유지됩니다.\n사용을 중단하려면 기법 연결을 모두 해제하세요.")), (42, add)), 0, 0);
            body.Controls.Add(Section("병종 정보", (39, FieldRow("병종명", name)), (39, FieldRow("기반 병종", basis)),
                (39, FieldRow("전투 외형", model)), (39, FieldRow("공격", attack)), (39, FieldRow("방어", defense)),
                (39, FieldRow("편제금", cost)), (32, Note("병종 설명   ·   최대 80자")), (37, description),
                (36, Note("정보  ›  기타  ›  병종  ›  설명")), (0, preview),
                (58, Note("같은 병과의 외형을 선택할 수 있습니다.\n이동과 병과 보너스는 기반 병종을 따릅니다."))), 1, 0);
            body.Controls.Add(Section("해금 기법", (38, search), (0, skills), (42, link),
                (63, related), (29, Note("선택한 기법 소개   ·   최대 100자")), (37, intro),
                (58, Note("연결한 기법 중 하나를 열면 편제할 수 있습니다.\n고유 기법은 해당 계통에서 일반 기법을 대체합니다."))), 2, 0);
            var footer = new Panel { Dock = DockStyle.Bottom, Height = 58, Padding = new Padding(18, 6, 18, 10) };
            var save = ActionButton("병종·기법 저장", 156, SaveBook, true);
            save.Dock = DockStyle.Right;
            var close = ActionButton("닫기", 100, Close);
            close.Dock = DockStyle.Right;
            footer.Controls.AddRange([Note("게임을 종료한 뒤 저장하세요. 변경은 다음 실행부터 적용됩니다."), close, save]);
            Controls.AddRange([body, footer]);

            basis.Items.AddRange(Types);
            for (int i = 0; i < book.Rows.Count; i++) rows.Items.Add(RowName(i));
            rows.SelectedIndexChanged += (_,_) => BindRow();
            basis.SelectedIndexChanged += (_,_) => {
                if (binding || Index < 0) return;
                binding = true;
                BindModels(book.Rows[Index].Model);
                binding = false;
                UpdateRow();
            };
            model.SelectedIndexChanged += (_,_) => UpdateRow();
            foreach (var box in new[] { name, description }) box.TextChanged += (_,_) => UpdateRow();
            foreach (var stat in new[] { attack, defense, cost }) stat.ValueChanged += (_,_) => UpdateRow();
            search.TextChanged += (_,_) => Filter();
            skills.SelectedIndexChanged += (_,_) => { if (!binding) BindSkill(); };
            skills.DoubleClick += (_,_) => Toggle();
            intro.TextChanged += (_,_) => {
                if (binding || Key is not {} key) return;
                book.SetIntro(key, intro.Text);
                dirty = true;
            };
            FormClosing += (_,e) => {
                if (dirty && MessageBox.Show(this, "저장하지 않은 병종과 기법 변경을 버릴까요?", Text,
                    MessageBoxButtons.YesNo, MessageBoxIcon.Question, MessageBoxDefaultButton.Button2) != DialogResult.Yes)
                    e.Cancel = true;
            };
            rows.SelectedIndex = 0;
        }

        string RowName(int i) => $"{i+21}    {book.Rows[i].Name}";
        void BindModels(int selected)
        {
            int start = basis.SelectedIndex / 4 * 4;
            model.Items.Clear();
            model.Items.AddRange(Types[start..(start+4)]);
            model.SelectedIndex = (selected - 1) / 4 == start / 4 ? selected - 1 - start : basis.SelectedIndex % 4;
        }

        void BindRow()
        {
            if (binding || Index < 0) return;
            binding = true;
            var row = book.Rows[Index];
            name.Text = row.Name;
            description.Text = row.Description;
            basis.SelectedIndex = row.Base - 1;
            BindModels(row.Model);
            attack.Value = row.Attack;
            defense.Value = row.Defense;
            cost.Value = row.Cost;
            add.Enabled = book.Rows.Count < 9;
            add.Text = $"병종 추가   ({9-book.Rows.Count}칸 남음)";
            binding = false;
            Filter(true);
        }

        void UpdateRow()
        {
            if (binding || Index < 0 || model.SelectedIndex < 0) return;
            binding = true;
            int index = Index;
            book.Rows[index] = new(index+21, basis.SelectedIndex+1, (int)cost.Value, (int)attack.Value,
                (int)defense.Value, name.Text, description.Text, 1 + basis.SelectedIndex / 4 * 4 + model.SelectedIndex);
            rows.Items[index] = RowName(index);
            dirty = true;
            binding = false;
            Preview();
        }

        void Filter(bool first = false)
        {
            string? previous = first ? null : Key;
            binding = true;
            visible = book.Keys.Where(k => book.Caption(k).Contains(search.Text.Trim(), StringComparison.OrdinalIgnoreCase))
                .OrderByDescending(k => book.Linked(k, Index + 21)).ToArray();
            skills.BeginUpdate();
            skills.Items.Clear();
            foreach (string k in visible) skills.Items.Add((book.Linked(k, Index + 21) ? "●  " : "     ") + book.Caption(k));
            if (visible.Length > 0) skills.SelectedIndex = Math.Max(0, Array.IndexOf(visible, previous));
            skills.EndUpdate();
            binding = false;
            BindSkill();
        }

        void BindSkill()
        {
            binding = true;
            link.Enabled = intro.Enabled = Key != null;
            intro.Text = Key is {} key ? book.Intro(key) : "";
            link.Text = Key is {} k && book.Linked(k, Index + 21) ? "선택한 기법 연결 해제" : "이 기법에 연결";
            binding = false;
            Preview();
        }

        void Preview()
        {
            var names = book.UnlockText(Index + 21);
            preview.Text = name.Text + "\n" + description.Text + "\n" +
                (names.Length == 0 ? "편제 불가" : "해금 기법 「" + names + "」");
            var types = book.Rows.Where(r => Key is {} key && book.Linked(key, r.Id)).Select(r => r.Name);
            related.Text = Key == null ? "일치하는 기법이 없습니다." : "이 기법으로 열리는 풍운 병종\n" + string.Join(", ", types.DefaultIfEmpty("없음"));
        }

        void Toggle()
        {
            if (Index < 0 || Key is not {} key) return;
            book.Toggle(key, Index + 21);
            dirty = true;
            Filter();
        }

        void SaveBook()
        {
            if (!dirty) { Close(); return; }
            var missing = book.Rows.Where(r => !book.Keys.Any(k => book.Linked(k, r.Id))).Select(r => r.Name).ToArray();
            string warning = missing.Length == 0 ? "" : $"연결이 없어 편제할 수 없는 병종\n{string.Join(", ", missing)}\n\n";
            if (MessageBox.Show(this, warning + "병종과 기법을 함께 저장할까요?", Text,
                MessageBoxButtons.YesNo, MessageBoxIcon.Question) != DialogResult.Yes) return;
            try
            {
                var backup = book.Save();
                dirty = false;
                MessageBox.Show(this, "저장했습니다.\n백업 위치\n" + backup, Text);
                DialogResult = DialogResult.OK;
            }
            catch (Exception ex) { MessageBox.Show(this, ex.Message, Text, MessageBoxButtons.OK, MessageBoxIcon.Warning); }
        }
    }
}
