namespace Wind;

sealed partial class Editor
{
    void OpenSoldiers()
    {
        if (!grid.EndEdit()) return;

        if (model.Changes != 0)
        {
            Error("먼저 표의 변경 사항을 저장하거나 실행 취소하세요.");
            return;
        }

        if (mod.Length == 0) OpenMod();
        if (mod.Length == 0) return;

        try
        {
            using var dialog = new SoldierWindow(new SoldierBook(mod, fix));
            if (dialog.ShowDialog(this) == DialogResult.OK)
                LoadFiles(mod, save, fix, current?.Group ?? "", current?.Title ?? "");
        }
        catch (Exception ex) { Error(ex.Message); }
    }

    internal sealed class SoldierWindow : WindWindow
    {
        protected override bool StartMaximized=>true;
        protected override Size LayoutSize=>new(1250,775);
        internal static readonly string[] Types =
            ["경보병","중보병","정예보병","만병","경기병","중기병","정예기병","유목기병","궁병","노병",
                "정예궁병","연노병"];
        internal static readonly string[] ExistingNames =
            [.. Types, "주가","몽충","누선","투함","근위병","친위대","금위궁","호표기"];
        readonly CheckBox setAttack = new(), setDefense = new(), setCost = new();
        readonly Label hint = Note(""), rules = Note("");
        readonly SoldierBook book;
        readonly ListBox rows = new() { Dock = DockStyle.Fill, IntegralHeight = false };
        readonly ListBox skills = new() { Dock = DockStyle.Fill, IntegralHeight = false };
        readonly TextBox name = new() { MaxLength = 6 },
            description = new() { MaxLength = 80, Multiline = true, ScrollBars = ScrollBars.Vertical };
        readonly NodeSearchBox search = new() { AccessibleName = "기법명 또는 계통 검색" };

        readonly TextBox intro =
            new() { MaxLength = 100, Multiline = true, ScrollBars = ScrollBars.Vertical,
                PlaceholderText = "일반 기법은 비워 두면 원래 소개가 표시됩니다." };

        readonly WindCombo basis = new() { DropDownStyle = ComboBoxStyle.DropDownList };
        readonly WindCombo model = new() { DropDownStyle = ComboBoxStyle.DropDownList };
        readonly NumericUpDown attack = Stat(1), defense = Stat(1), cost = Stat(0);
        readonly Label preview = Note(""), related = Note("");
        readonly NumericUpDown initiative = Stat(0), damage = Stat(0), range = new() { Minimum = 1, Maximum = 4 };
        readonly CheckBox setInitiative = new(), setDamage = new(), setRange = new();
        readonly Button add, link, reset;
        string[] visible = [];
        bool binding, dirty;
        int Id => rows.SelectedIndex + 1;
        int Index => Id - 21;

        IEnumerable<int> Extras => Enumerable.Range(17, 4 + book.Rows.Count);
        string UnitName(int id) => id <= 20 ? book.Existing[id-1].Name ?? ExistingNames[id-1] : book.Rows[id-21].Name;
        string? Key => skills.SelectedIndex is int i && i >= 0 && i < visible.Length ? visible[i] : null;

        static NumericUpDown Stat(int min) => new() { Minimum = min, Maximum = 255 };
        internal static Label Note(string text) =>
            new() { Text = text, TextAlign = ContentAlignment.MiddleLeft, Dock = DockStyle.Fill, AutoEllipsis = true };

        internal static TableLayoutPanel Section(string heading, params (int height, Control control)[] parts)
        {
            var layout = new TableLayoutPanel { Dock = DockStyle.Fill, ColumnCount = 1, RowCount = parts.Length + 1,
                Padding = new Padding(12), Margin = new Padding(6), Name = "surface", BackColor = PanelColor };
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 46));
            var label = Note(heading);
            label.Font = Face(12, true);
            label.Name = "accent";
            label.Padding = new Padding(6,0,0,0);
            layout.Controls.Add(label, 0, 0);

            int row = 1;
            foreach (var (height, child) in parts)
            {
                layout.RowStyles.Add(height == 0 ? new RowStyle(SizeType.Percent, 100)
                    : new RowStyle(SizeType.Absolute, height));
                child.Dock = DockStyle.Fill;
                layout.Controls.Add(child, 0, row++);
            }

            return layout;
        }

        internal static Control FieldRow(string title, Control input)
        {
            var panel = new Panel();
            var label = Note(title);
            label.Dock = DockStyle.Left;
            label.Width = 110;
            input.Dock = DockStyle.Fill;
            panel.Controls.AddRange([input, label]);

            return panel;
        }

        Control StatRow(string title, NumericUpDown input, CheckBox change)
        {
            var panel = new Panel();
            change.Text = title;
            change.Dock = DockStyle.Left;
            change.Width = 110;
            input.Dock = DockStyle.Fill;
            input.AccessibleName = title;

            change.CheckedChanged += (_,_) => {
                if (binding) return;

                input.Enabled = change.Checked;
                UpdateRow();
                BindRow();
            };

            panel.Controls.AddRange([input, change]);
            return panel;
        }

        internal SoldierWindow(SoldierBook book)
        {
            this.book = book;
            Text = "풍운 에디터    ·    병종과 해금 기법";
            Font = Face(10);
            StartPosition = FormStartPosition.Manual;

            var area = Screen.FromPoint(Cursor.Position).WorkingArea;
            Shown += (_, _) => CenterIn(this, area);
            AutoScaleMode = AutoScaleMode.Dpi;
            AutoScaleDimensions = new SizeF(96,96);
            MinimumSize = new Size(1030, 695);
            Size = new Size(1250, 775);
            CenterIn(this, area);

            var body = new TableLayoutPanel { Dock = DockStyle.Fill, Padding = new Padding(10), ColumnCount = 3,
                RowCount = 1 };
            foreach (int width in new[] { 20, 39, 41 }) body.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, width));
            body.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
            add = ActionButton("병종 추가", 140, () => {
                var row = book.Add();
                dirty = true;
                rows.SelectedIndex = rows.Items.Add(RowName(row.Id));
                name.SelectAll();
                name.Focus();
            }, true);
            link = ActionButton("이 기법에 연결", 180, Toggle, true);
            body.Controls.Add(Section("전체 병종", (0, rows), (88, hint), (42, add)), 0, 0);
            reset = ActionButton("선택 병종 기본값 복구", 180, () => {
                book.Existing[Id-1] = new(Id);
                dirty = true;
                rows.Items[Id-1] = RowName(Id);
                BindRow();
            });

            Control Pair(Control a, Control b)
            {
                var pair = new TableLayoutPanel { RowCount = 1, ColumnCount = 2 };
                pair.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 50));
                pair.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 50));
                a.Dock = b.Dock = DockStyle.Fill;
                pair.Controls.Add(a, 0, 0);
                pair.Controls.Add(b, 1, 0);

                return pair;
            }

            body.Controls.Add(Section("병종 정보", (39, FieldRow("병종명", name)), (39, FieldRow("기반 병종", basis)),
                (39, FieldRow("전투 외형", model)),
                (40, Pair(StatRow("공격", attack, setAttack), StatRow("방어", defense, setDefense))),
                (40, Pair(StatRow("편제금", cost, setCost), StatRow("선공", initiative, setInitiative))),
                (40, Pair(StatRow("통상공격 %", damage, setDamage), StatRow("사거리(칸)", range, setRange))),
                (32, Note("병종 설명   ·   최대 80자")), (62, description),
                (39, reset), (0, preview),
                (58, rules)), 1, 0);
            body.Controls.Add(Section("해금 기법", (44, search.Framed(DockStyle.Fill)), (0, skills), (42, link),
                (63, related), (29, Note("선택한 기법 소개   ·   최대 100자")), (68, intro),
                (58, Note("연결한 기법 중 하나를 열면 편제할 수 있습니다.\n고유 기법은 해당 계통에서 일반 기법을 대체합니다."))), 2, 0);
            var footer = new Panel { Dock = DockStyle.Bottom, Height = 58, Padding = new Padding(18, 6, 18, 10) };
            var save = ActionButton("병종·기법 저장", 156, SaveBook, true);
            save.Dock = DockStyle.Right;

            var close = ActionButton("닫기", 100, Close);
            close.Dock = DockStyle.Right;
            footer.Controls.AddRange([Note("게임을 종료한 뒤 저장하세요. 변경은 다음 실행부터 적용됩니다."),
                close, save]);
            Controls.AddRange([body, footer]);

            basis.Items.AddRange(Types);
            for (int id = 1; id <= 20 + book.Rows.Count; id++) rows.Items.Add(RowName(id));
            rows.SelectedIndexChanged += (_,_) => BindRow();

            basis.SelectedIndexChanged += (_,_) => {
                if (binding || Index < 0) return;

                binding = true;
                BindModels(book.Rows[Index].Model);
                binding = false;
                UpdateRow();
                BindRow();
            };

            model.SelectedIndexChanged += (_,_) => UpdateRow();
            foreach (var box in new[] { name, description }) box.TextChanged += (_,_) => UpdateRow();
            foreach (var stat in new[] { attack, defense, cost, initiative, damage, range })
                stat.ValueChanged += (_,_) => UpdateRow();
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
                    MessageBoxButtons.YesNo, MessageBoxIcon.Question, MessageBoxDefaultButton.Button2)
                    != DialogResult.Yes)
                    e.Cancel = true;
            };

            rows.SelectedIndex = 20;
        }

        string RowName(int id) => $"{id:00}   {(id <= 16 ? "기본" : id <= 20 ? "공용" : "풍운")}   {UnitName(id)}";

        void BindModels(int selected)
        {
            int start = basis.SelectedIndex / 4 * 4;
            model.Items.Clear();
            model.Items.AddRange(Types[start..(start+4)]);
            model.SelectedIndex = (selected - 1) / 4 == start / 4 ? selected - 1 - start : basis.SelectedIndex % 4;
        }

        void BindRow()
        {
            if (binding || Id == 0) return;

            binding = true;
            bool own = Id >= 21;
            var row = own ? book.Rows[Index] : null;
            var change = own ? null : book.Existing[Id-1];
            var source = book.Defaults.GetValueOrDefault(Id);
            description.ReadOnly = !own;
            reset.Enabled = !own;
            basis.Enabled = model.Enabled = own;
            search.Enabled = skills.Enabled = Id >= 17;
            name.Text = UnitName(Id);
            description.Text = row?.Description ?? (Id <= 16 ? "원작 설명 유지" : "공용 병종 설명 유지");
            basis.SelectedIndex = (row?.Base ?? 0) - 1;
            if (row != null) BindModels(row.Model);
            else model.Items.Clear();

            void BindStat(NumericUpDown input, CheckBox check, int? value, int? original)
            {
                check.Enabled = !own;
                input.Enabled = check.Checked = value.HasValue;
                input.Value =
                    Math.Min(input.Maximum, value ?? original ?? (input == cost ? 0 : input == range ? 1 : 100));
                input.Text = value.HasValue || original.HasValue ? input.Value.ToString() : "";
            }

            BindStat(attack, setAttack, row?.Attack ?? change?.Attack, source?.Attack);
            BindStat(defense, setDefense, row?.Defense ?? change?.Defense, source?.Defense);
            BindStat(cost, setCost, row?.Cost ?? change?.Cost, source?.Cost);
            var inherited = own ? book.Defaults.GetValueOrDefault(row!.Base) : source;
            BindStat(initiative, setInitiative, change?.Initiative, inherited?.Initiative);
            BindStat(damage, setDamage, change?.Damage, inherited?.Damage);
            BindStat(range, setRange, change?.Range + 1, inherited?.Range + 1);
            hint.Text = own ? "풍운 병종은 29번까지 추가할 수 있습니다." :
                "바꿀 항목만 체크하세요. 체크를 풀면 원래 값을 사용합니다.";
            rules.Text = own ? "이동과 병과 보너스는 기반 병종을 따릅니다." :
                Id > 16 ? "병용 시 사거리 4칸만 풍운이 적용하고 나머지 수치는 통합치트를 따릅니다." :
                source == null ? "원작 파일이 없어 기본 수치를 표시할 수 없습니다." :
                $"원작 수치   공격 {source.Attack}   방어 {source.Defense}   편제금 {source.Cost}";
            add.Enabled = book.Rows.Count < 9;
            add.Text = $"병종 추가   ({9-book.Rows.Count}칸 남음)";
            binding = false;
            Filter(true);
        }

        void UpdateRow()
        {
            if (binding || Id == 0) return;

            if (Id <= 20)
            {
                book.Existing[Id-1] = new(Id, setCost.Checked ? (int)cost.Value : null,
                    setAttack.Checked ? (int)attack.Value : null, setDefense.Checked ? (int)defense.Value : null,
                    setInitiative.Checked ? (int)initiative.Value : null, setDamage.Checked ? (int)damage.Value : null,
                    setRange.Checked ? (int)range.Value - 1 : null,
                    name.Text == ExistingNames[Id-1] ? null : name.Text);
                binding = true;
                rows.Items[Id-1] = RowName(Id);
                binding = false;
                dirty = true;
                Preview();

                return;
            }

            if (model.SelectedIndex < 0) return;

            binding = true;
            int index = Index;
            book.Rows[index] = new(index+21, basis.SelectedIndex+1, (int)cost.Value, (int)attack.Value,
                (int)defense.Value, name.Text, description.Text, 1 + basis.SelectedIndex / 4 * 4 + model.SelectedIndex);
            rows.Items[Id-1] = RowName(Id);
            dirty = true;
            binding = false;
            Preview();
        }

        void Filter(bool first = false)
        {
            string? previous = first ? null : Key;
            binding = true;
            visible = Id < 17 ? []
                : book.Keys.Where(k => book.Caption(k).Contains(search.Text.Trim(), StringComparison.OrdinalIgnoreCase))
                .OrderByDescending(k => book.Linked(k, Id)).ToArray();
            skills.BeginUpdate();
            skills.Items.Clear();
            foreach (string k in visible) skills.Items.Add((book.Linked(k, Id) ? "●  " : "     ") + book.Caption(k));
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
            link.Text = Key is {} k && book.Linked(k, Id) ? "선택한 기법 연결 해제" : "이 기법에 연결";
            binding = false;
            Preview();
        }

        void Preview()
        {
            if (Id < 17)
            {
                preview.Text = "기본 병종의 편제 조건과 외형은 원작을 따릅니다.";
                related.Text = "해금 기법은 추가 병종에만 연결할 수 있습니다.";
                return;
            }

            var names = book.UnlockText(Id);
            preview.Text = name.Text + "\n" + description.Text + "\n" +
                (names.Length == 0 ? "풍운 기법으로 편제 불가" : "해금 기법 「" + names + "」");
            var types = Extras.Where(id => Key is {} key && book.Linked(key, id)).Select(UnitName);
            related.Text = Key == null ? "일치하는 기법이 없습니다."
                : "이 기법으로 열리는 추가 병종\n" + string.Join(", ", types.DefaultIfEmpty("없음"));
        }

        void Toggle()
        {
            if (Id < 17 || Key is not {} key) return;

            book.Toggle(key, Id);
            dirty = true;
            Filter();
        }

#if EDITOR_TESTS
        internal void VisitAll()
        {
            for (int i = 0; i < rows.Items.Count; i++)
            {
                rows.SelectedIndex = i;
                Application.DoEvents();
            }
        }

        internal void CheckExisting()
        {
            rows.SelectedIndex = 0;
            Require(!link.Enabled && !attack.Enabled && !name.ReadOnly && reset.Enabled, "기본 병종 편집 범위");
            setAttack.Checked = true;
            attack.Value = 142;
            name.Text = "보병시험";
            setInitiative.Checked = setDamage.Checked = setRange.Checked = true;
            initiative.Value = 0;
            damage.Value = 130;
            range.Value = 4;
            Require(book.Existing[0].Range == 3, "사거리 네 칸");
            range.Value = 3;
            setDefense.Checked = true;
            defense.Value = 121;
            setDefense.Checked = false;
            rows.SelectedIndex = 15;
            setCost.Checked = true;
            cost.Value = 0;
            rows.SelectedIndex = 18;
            Require(range.Value == 3 && !setRange.Checked, "금위궁 기본 사거리");
            rows.SelectedIndex = 19;
            Require(link.Enabled && !model.Enabled && !cost.Enabled, "통합치트 편집 범위");
            setDefense.Checked = true;
            defense.Value = 155;
            reset.PerformClick();
            Require(!setDefense.Checked && defense.Value == 60 && initiative.Value == 50, "선택 병종 복구");
            setDefense.Checked = true;
            defense.Value = 155;
            rows.SelectedIndex = 20;
            Require(model.Enabled && attack.Enabled && !name.ReadOnly, "풍운 편집 범위");
            rows.SelectedIndex = 19;
            Require(defense.Value == 155 && setDefense.Checked, "병종 전환");
            dirty = false;
        }
#endif
        void SaveBook()
        {
            if (!dirty)
            {
                Close();
                return;
            }

            var missing = Extras.Where(id => !book.Keys.Any(k => book.Linked(k, id))).Select(UnitName).ToArray();
            string warning = missing.Length == 0 ? "" : $"풍운 해금 기법이 없는 병종\n{string.Join(", ", missing)}\n\n";
            if (MessageBox.Show(this, warning + "병종과 기법을 함께 저장할까요?", Text,
                MessageBoxButtons.YesNo, MessageBoxIcon.Question) != DialogResult.Yes) return;

            try
            {
                var backup = book.Save();
                dirty = false;
                MessageBox.Show(this, "저장했습니다.\n백업 위치\n" + backup, Text);
                DialogResult = DialogResult.OK;
            }
            catch (Exception ex)
            {
                MessageBox.Show(this, ex.Message, Text, MessageBoxButtons.OK, MessageBoxIcon.Warning);
            }
        }
    }
}
