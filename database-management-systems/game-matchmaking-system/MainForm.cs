using System.Data;
using Npgsql;

namespace GameMatchmakingApp;

public sealed class ComboItem
{
    public int Id { get; }
    public string Label { get; }

    public ComboItem(int id, string label)
    {
        Id = id;
        Label = label;
    }

    public override string ToString() => Label;
}

public class MainForm : Form
{
    private readonly TabControl tabs = new() { Dock = DockStyle.Fill };

    private DataGridView dgvPlayers = null!;
    private TextBox txtSearchPlayer = null!;
    private ComboBox cmbSearchRegion = null!;
    private TextBox txtRiotId = null!;
    private TextBox txtEmail = null!;
    private ComboBox cmbPlayerRegion = null!;
    private NumericUpDown numLevel = null!;
    private NumericUpDown numMmr = null!;
    private NumericUpDown numLp = null!;
    private ComboBox cmbPrimaryRole = null!;
    private ComboBox cmbSecondaryRole = null!;
    private int? selectedPlayerId;

    private ComboBox cmbQueueMode = null!;
    private ComboBox cmbQueueRegion = null!;
    private ComboBox cmbQueuePlayer = null!;
    private ComboBox cmbQueuePrimary = null!;
    private ComboBox cmbQueueSecondary = null!;
    private DataGridView dgvQueue = null!;
    private DataGridView dgvQueueOutput = null!;
    private Label lblQueueOutputTitle = null!;

    private DataGridView dgvMatches = null!;
    private DataGridView dgvMatchPlayers = null!;
    private int? selectedMatchId;

    private ComboBox cmbPenaltyPlayer = null!;
    private ComboBox cmbPenaltyType = null!;
    private TextBox txtPenaltyReason = null!;
    private NumericUpDown numPenaltyLp = null!;
    private NumericUpDown numPenaltyMinutes = null!;
    private DataGridView dgvPenalties = null!;
    private DataGridView dgvMmrHistory = null!;

    private DataGridView dgvModes = null!;

    public MainForm()
    {
        Text = "LoL Oyun Eşleştirme Sistemi (Database-First - PostgreSQL)";
        Size = new Size(1220, 740);
        MinimumSize = new Size(1050, 650);
        StartPosition = FormStartPosition.CenterScreen;
        Font = new Font("Segoe UI", 9.5f);

        var header = new Panel
        {
            Dock = DockStyle.Top,
            Height = 46,
            BackColor = Color.FromArgb(20, 38, 72),
            Padding = new Padding(14, 0, 14, 0)
        };
        var lblHeader = new Label
        {
            Text = "LoL Matchmaking Yönetim Paneli  |  Veritabanı: game_matchmaking_db",
            ForeColor = Color.White,
            Font = new Font("Segoe UI", 11f, FontStyle.Bold),
            Dock = DockStyle.Fill,
            TextAlign = ContentAlignment.MiddleLeft
        };
        header.Controls.Add(lblHeader);

        tabs.TabPages.Add(BuildPlayersTab());
        tabs.TabPages.Add(BuildQueueTab());
        tabs.TabPages.Add(BuildMatchesTab());
        tabs.TabPages.Add(BuildPenaltiesAndHistoryTab());
        tabs.TabPages.Add(BuildGameModesTab());

        tabs.SelectedIndexChanged += (_, _) => RefreshCurrentTab();

        Controls.Add(tabs);
        Controls.Add(header);

        Load += (_, _) => InitializeData();
    }

    private static DataGridView CreateGrid()
    {
        return new DataGridView
        {
            Dock = DockStyle.Fill,
            ReadOnly = true,
            AllowUserToAddRows = false,
            AllowUserToDeleteRows = false,
            SelectionMode = DataGridViewSelectionMode.FullRowSelect,
            MultiSelect = false,
            AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode.Fill,
            BackgroundColor = Color.White,
            BorderStyle = BorderStyle.FixedSingle,
            RowHeadersVisible = false,
            AlternatingRowsDefaultCellStyle = new DataGridViewCellStyle
            {
                BackColor = Color.FromArgb(245, 248, 252)
            }
        };
    }

    private static Button CreateButton(string text, Color backColor, int width = 125)
    {
        return new Button
        {
            Text = text,
            Width = width,
            Height = 32,
            BackColor = backColor,
            ForeColor = Color.White,
            FlatStyle = FlatStyle.Flat,
            Cursor = Cursors.Hand,
            Margin = new Padding(4, 2, 4, 2)
        };
    }

    private TabPage BuildPlayersTab()
    {
        var page = new TabPage("Oyuncular (CRUD)");
        var root = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 2,
            RowCount = 2,
            Padding = new Padding(10)
        };
        root.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 70));
        root.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 30));
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 48));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 100));

        var searchBar = new FlowLayoutPanel
        {
            Dock = DockStyle.Fill,
            WrapContents = false,
            Padding = new Padding(0, 5, 0, 0)
        };
        txtSearchPlayer = new TextBox { Width = 220, PlaceholderText = "Riot ID veya e-posta ara..." };
        cmbSearchRegion = new ComboBox { Width = 140, DropDownStyle = ComboBoxStyle.DropDownList };
        var btnSearch = CreateButton("Ara", Color.FromArgb(30, 64, 120), 85);
        var btnShowAll = CreateButton("Tümünü Göster", Color.FromArgb(90, 100, 115), 120);

        btnSearch.Click += (_, _) => LoadPlayers();
        btnShowAll.Click += (_, _) =>
        {
            txtSearchPlayer.Clear();
            if (cmbSearchRegion.Items.Count > 0) cmbSearchRegion.SelectedIndex = 0;
            LoadPlayers();
        };

        searchBar.Controls.Add(new Label { Text = "Arama:", AutoSize = true, Padding = new Padding(0, 6, 4, 0) });
        searchBar.Controls.Add(txtSearchPlayer);
        searchBar.Controls.Add(new Label { Text = "Bölge:", AutoSize = true, Padding = new Padding(10, 6, 4, 0) });
        searchBar.Controls.Add(cmbSearchRegion);
        searchBar.Controls.Add(btnSearch);
        searchBar.Controls.Add(btnShowAll);

        root.Controls.Add(searchBar, 0, 0);
        root.SetColumnSpan(searchBar, 2);

        dgvPlayers = CreateGrid();
        dgvPlayers.CellClick += DgvPlayers_CellClick;
        root.Controls.Add(dgvPlayers, 0, 1);

        var formBox = new GroupBox
        {
            Text = "Oyuncu Bilgileri (Ekle / Güncelle / Sil)",
            Dock = DockStyle.Fill,
            Padding = new Padding(10)
        };
        var formLayout = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 2,
            RowCount = 10
        };
        formLayout.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 105));
        formLayout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));

        txtRiotId = new TextBox { Dock = DockStyle.Fill, PlaceholderText = "Örn: Ahmet#TR1" };
        txtEmail = new TextBox { Dock = DockStyle.Fill, PlaceholderText = "Örn: ahmet@mail.com" };
        cmbPlayerRegion = new ComboBox { Dock = DockStyle.Fill, DropDownStyle = ComboBoxStyle.DropDownList };
        numLevel = new NumericUpDown { Dock = DockStyle.Fill, Minimum = 1, Maximum = 999, Value = 30 };
        numMmr = new NumericUpDown { Dock = DockStyle.Fill, Minimum = 0, Maximum = 4000, Value = 1350 };
        numLp = new NumericUpDown { Dock = DockStyle.Fill, Minimum = 0, Maximum = 2000, Value = 0 };
        cmbPrimaryRole = new ComboBox { Dock = DockStyle.Fill, DropDownStyle = ComboBoxStyle.DropDownList };
        cmbSecondaryRole = new ComboBox { Dock = DockStyle.Fill, DropDownStyle = ComboBoxStyle.DropDownList };

        AddFormRow(formLayout, 0, "Riot ID:", txtRiotId);
        AddFormRow(formLayout, 1, "E-posta:", txtEmail);
        AddFormRow(formLayout, 2, "Bölge:", cmbPlayerRegion);
        AddFormRow(formLayout, 3, "Hesap Seviyesi:", numLevel);
        AddFormRow(formLayout, 4, "MMR:", numMmr);
        AddFormRow(formLayout, 5, "LP:", numLp);
        AddFormRow(formLayout, 6, "Birincil Rol:", cmbPrimaryRole);
        AddFormRow(formLayout, 7, "İkincil Rol:", cmbSecondaryRole);

        var crudButtons = new FlowLayoutPanel
        {
            Dock = DockStyle.Fill,
            Padding = new Padding(0, 8, 0, 0)
        };
        var btnAdd = CreateButton("Ekle", Color.FromArgb(28, 125, 70), 85);
        var btnUpdate = CreateButton("Güncelle", Color.FromArgb(200, 120, 20), 90);
        var btnDelete = CreateButton("Sil", Color.FromArgb(180, 45, 45), 75);
        var btnClear = CreateButton("Temizle", Color.FromArgb(100, 110, 120), 85);

        btnAdd.Click += BtnAddPlayer_Click;
        btnUpdate.Click += BtnUpdatePlayer_Click;
        btnDelete.Click += BtnDeletePlayer_Click;
        btnClear.Click += (_, _) => ClearPlayerForm();

        crudButtons.Controls.AddRange(new Control[] { btnAdd, btnUpdate, btnDelete, btnClear });
        formLayout.RowStyles.Add(new RowStyle(SizeType.Absolute, 85));
        formLayout.Controls.Add(crudButtons, 0, 8);
        formLayout.SetColumnSpan(crudButtons, 2);

        var lblNote = new Label
        {
            Text = "Not: MMR güncellendiğinde tetikleyici (trg_player_mmr_rank_update) oyuncunun rank bilgisini otomatik günceller ve mmr_history tablosuna kaydeder.",
            Dock = DockStyle.Fill,
            ForeColor = Color.DimGray,
            Font = new Font("Segoe UI", 8.5f)
        };
        formLayout.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
        formLayout.Controls.Add(lblNote, 0, 9);
        formLayout.SetColumnSpan(lblNote, 2);

        formBox.Controls.Add(formLayout);
        root.Controls.Add(formBox, 1, 1);

        page.Controls.Add(root);
        return page;
    }

    private TabPage BuildQueueTab()
    {
        var page = new TabPage("Eşleştirme Kuyruğu");
        var root = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 1,
            RowCount = 5,
            Padding = new Padding(10)
        };
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 44));
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 44));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 55));
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 26));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 45));

        var filterBar = new FlowLayoutPanel { Dock = DockStyle.Fill, WrapContents = false };
        cmbQueueMode = new ComboBox { Width = 175, DropDownStyle = ComboBoxStyle.DropDownList };
        cmbQueueRegion = new ComboBox { Width = 135, DropDownStyle = ComboBoxStyle.DropDownList };
        cmbQueueMode.SelectedIndexChanged += (_, _) => LoadQueue();
        cmbQueueRegion.SelectedIndexChanged += (_, _) => LoadQueue();

        var btnRefresh = CreateButton("Kuyruğu Yenile", Color.FromArgb(90, 100, 115), 115);
        var btnStatus = CreateButton("Kuyruk Özeti", Color.FromArgb(30, 90, 150), 115);
        var btnExpand = CreateButton("Aralıkları Genişlet", Color.FromArgb(190, 115, 20), 140);
        var btnMatch = CreateButton("Eşleştirme Başlat", Color.FromArgb(28, 125, 70), 140);

        btnRefresh.Click += (_, _) => LoadQueue();
        btnStatus.Click += BtnQueueStatus_Click;
        btnExpand.Click += BtnExpandRanges_Click;
        btnMatch.Click += BtnRunMatchmaking_Click;

        filterBar.Controls.Add(new Label { Text = "Mod:", AutoSize = true, Padding = new Padding(0, 7, 4, 0) });
        filterBar.Controls.Add(cmbQueueMode);
        filterBar.Controls.Add(new Label { Text = "Bölge:", AutoSize = true, Padding = new Padding(8, 7, 4, 0) });
        filterBar.Controls.Add(cmbQueueRegion);
        filterBar.Controls.Add(btnRefresh);
        filterBar.Controls.Add(btnStatus);
        filterBar.Controls.Add(btnExpand);
        filterBar.Controls.Add(btnMatch);
        root.Controls.Add(filterBar, 0, 0);

        var addBar = new FlowLayoutPanel { Dock = DockStyle.Fill, WrapContents = false };
        cmbQueuePlayer = new ComboBox { Width = 200, DropDownStyle = ComboBoxStyle.DropDownList };
        cmbQueuePrimary = new ComboBox { Width = 110, DropDownStyle = ComboBoxStyle.DropDownList };
        cmbQueueSecondary = new ComboBox { Width = 110, DropDownStyle = ComboBoxStyle.DropDownList };
        var btnEnqueue = CreateButton("Kuyruğa Ekle", Color.FromArgb(30, 64, 120), 115);
        var btnCancelQueue = CreateButton("Seçiliyi İptal Et", Color.FromArgb(180, 45, 45), 125);

        btnEnqueue.Click += BtnEnqueue_Click;
        btnCancelQueue.Click += BtnCancelQueue_Click;

        addBar.Controls.Add(new Label { Text = "Oyuncu:", AutoSize = true, Padding = new Padding(0, 7, 4, 0) });
        addBar.Controls.Add(cmbQueuePlayer);
        addBar.Controls.Add(new Label { Text = "1. Rol:", AutoSize = true, Padding = new Padding(8, 7, 4, 0) });
        addBar.Controls.Add(cmbQueuePrimary);
        addBar.Controls.Add(new Label { Text = "2. Rol:", AutoSize = true, Padding = new Padding(8, 7, 4, 0) });
        addBar.Controls.Add(cmbQueueSecondary);
        addBar.Controls.Add(btnEnqueue);
        addBar.Controls.Add(btnCancelQueue);
        root.Controls.Add(addBar, 0, 1);

        dgvQueue = CreateGrid();
        root.Controls.Add(dgvQueue, 0, 2);

        lblQueueOutputTitle = new Label
        {
            Text = "Fonksiyon Çıktısı (fn_get_queue_status / fn_expand_queue_ranges):",
            Dock = DockStyle.Fill,
            Font = new Font("Segoe UI", 9.5f, FontStyle.Bold),
            TextAlign = ContentAlignment.BottomLeft
        };
        root.Controls.Add(lblQueueOutputTitle, 0, 3);

        dgvQueueOutput = CreateGrid();
        root.Controls.Add(dgvQueueOutput, 0, 4);

        page.Controls.Add(root);
        return page;
    }

    private TabPage BuildMatchesTab()
    {
        var page = new TabPage("Maçlar & Sonuçlandırma");
        var root = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 1,
            RowCount = 4,
            Padding = new Padding(10)
        };
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 44));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 46));
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 26));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 54));

        var bar = new FlowLayoutPanel { Dock = DockStyle.Fill, WrapContents = false };
        var btnRefresh = CreateButton("Maçları Yenile", Color.FromArgb(90, 100, 115), 120);
        var btnBlueWin = CreateButton("Blue Team (1) Kazandı", Color.FromArgb(30, 90, 165), 165);
        var btnRedWin = CreateButton("Red Team (2) Kazandı", Color.FromArgb(180, 45, 55), 165);
        var btnDeleteMatch = CreateButton("Seçili Maçı Sil", Color.FromArgb(110, 40, 40), 120);

        btnRefresh.Click += (_, _) => LoadMatches();
        btnBlueWin.Click += (_, _) => CompleteSelectedMatch(1);
        btnRedWin.Click += (_, _) => CompleteSelectedMatch(2);
        btnDeleteMatch.Click += BtnDeleteMatch_Click;

        bar.Controls.AddRange(new Control[] { btnRefresh, btnBlueWin, btnRedWin, btnDeleteMatch });
        root.Controls.Add(bar, 0, 0);

        dgvMatches = CreateGrid();
        dgvMatches.CellClick += DgvMatches_CellClick;
        root.Controls.Add(dgvMatches, 0, 1);

        var lblPlayers = new Label
        {
            Text = "Seçili Maçtaki Oyuncular (Takım, Atanan Rol, Şampiyon, MMR/LP Değişimi):",
            Dock = DockStyle.Fill,
            Font = new Font("Segoe UI", 9.5f, FontStyle.Bold),
            TextAlign = ContentAlignment.BottomLeft
        };
        root.Controls.Add(lblPlayers, 0, 2);

        dgvMatchPlayers = CreateGrid();
        root.Controls.Add(dgvMatchPlayers, 0, 3);

        page.Controls.Add(root);
        return page;
    }

    private TabPage BuildPenaltiesAndHistoryTab()
    {
        var page = new TabPage("Cezalar & MMR Geçmişi");
        var root = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 1,
            RowCount = 4,
            Padding = new Padding(10)
        };
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 44));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 45));
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 26));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 55));

        var bar = new FlowLayoutPanel { Dock = DockStyle.Fill, WrapContents = false };
        cmbPenaltyPlayer = new ComboBox { Width = 175, DropDownStyle = ComboBoxStyle.DropDownList };
        cmbPenaltyType = new ComboBox { Width = 135, DropDownStyle = ComboBoxStyle.DropDownList };
        cmbPenaltyType.Items.AddRange(new object[] { "DODGE_LOCKOUT", "AFK_PENALTY", "RANKED_BAN" });
        cmbPenaltyType.SelectedIndex = 0;

        txtPenaltyReason = new TextBox { Width = 170, Text = "Champion select dodge" };
        numPenaltyLp = new NumericUpDown { Width = 60, Minimum = 0, Maximum = 100, Value = 5 };
        numPenaltyMinutes = new NumericUpDown { Width = 65, Minimum = 5, Maximum = 1440, Value = 30 };

        var btnAddPenalty = CreateButton("Ceza Ekle", Color.FromArgb(180, 45, 45), 95);
        var btnDelPenalty = CreateButton("Seçili Cezayı Sil", Color.FromArgb(100, 110, 120), 120);

        btnAddPenalty.Click += BtnAddPenalty_Click;
        btnDelPenalty.Click += BtnDeletePenalty_Click;

        bar.Controls.Add(new Label { Text = "Oyuncu:", AutoSize = true, Padding = new Padding(0, 7, 3, 0) });
        bar.Controls.Add(cmbPenaltyPlayer);
        bar.Controls.Add(new Label { Text = "Tip:", AutoSize = true, Padding = new Padding(6, 7, 3, 0) });
        bar.Controls.Add(cmbPenaltyType);
        bar.Controls.Add(new Label { Text = "Sebep:", AutoSize = true, Padding = new Padding(6, 7, 3, 0) });
        bar.Controls.Add(txtPenaltyReason);
        bar.Controls.Add(new Label { Text = "LP:", AutoSize = true, Padding = new Padding(6, 7, 3, 0) });
        bar.Controls.Add(numPenaltyLp);
        bar.Controls.Add(new Label { Text = "Dk:", AutoSize = true, Padding = new Padding(6, 7, 3, 0) });
        bar.Controls.Add(numPenaltyMinutes);
        bar.Controls.Add(btnAddPenalty);
        bar.Controls.Add(btnDelPenalty);
        root.Controls.Add(bar, 0, 0);

        dgvPenalties = CreateGrid();
        root.Controls.Add(dgvPenalties, 0, 1);

        var lblHist = new Label
        {
            Text = "MMR ve Rank Değişim Geçmişi (mmr_history - Trigger 3 ile otomatik loglanır):",
            Dock = DockStyle.Fill,
            Font = new Font("Segoe UI", 9.5f, FontStyle.Bold),
            TextAlign = ContentAlignment.BottomLeft
        };
        root.Controls.Add(lblHist, 0, 2);

        dgvMmrHistory = CreateGrid();
        root.Controls.Add(dgvMmrHistory, 0, 3);

        page.Controls.Add(root);
        return page;
    }

    private TabPage BuildGameModesTab()
    {
        var page = new TabPage("Oyun Modları (Kalıtım)");
        var root = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 1,
            RowCount = 2,
            Padding = new Padding(10)
        };
        root.RowStyles.Add(new RowStyle(SizeType.Absolute, 38));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 100));

        var topPanel = new FlowLayoutPanel { Dock = DockStyle.Fill };
        var btnRefresh = CreateButton("Modları Yenile", Color.FromArgb(30, 64, 120), 120);
        btnRefresh.Click += (_, _) => LoadGameModes();
        topPanel.Controls.Add(btnRefresh);
        topPanel.Controls.Add(new Label
        {
            Text = "Üst Tablo: game_modes  |  Alt Tablolar (Kalıtım): ranked_modes & casual_modes",
            AutoSize = true,
            Padding = new Padding(12, 8, 0, 0),
            ForeColor = Color.DimGray
        });
        root.Controls.Add(topPanel, 0, 0);

        dgvModes = CreateGrid();
        root.Controls.Add(dgvModes, 0, 1);

        page.Controls.Add(root);
        return page;
    }

    private static void AddFormRow(TableLayoutPanel layout, int row, string labelText, Control control)
    {
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 34));
        layout.Controls.Add(new Label { Text = labelText, Anchor = AnchorStyles.Left, AutoSize = true }, 0, row);
        layout.Controls.Add(control, 1, row);
    }

    private void InitializeData()
    {
        try
        {
            LoadLookupCombos();
            LoadPlayers();
            LoadQueue();
            LoadMatches();
            LoadPenaltiesAndHistory();
            LoadGameModes();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void RefreshCurrentTab()
    {
        try
        {
            switch (tabs.SelectedIndex)
            {
                case 0:
                    LoadPlayers();
                    break;
                case 1:
                    LoadPlayerCombos();
                    LoadQueue();
                    break;
                case 2:
                    LoadMatches();
                    break;
                case 3:
                    LoadPlayerCombos();
                    LoadPenaltiesAndHistory();
                    break;
                case 4:
                    LoadGameModes();
                    break;
            }
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void LoadLookupCombos()
    {
        var regions = DbHelper.ExecuteQuery("SELECT region_id, region_code, region_name FROM regions ORDER BY region_id");
        cmbSearchRegion.Items.Clear();
        cmbSearchRegion.Items.Add(new ComboItem(0, "Tüm Bölgeler"));
        cmbPlayerRegion.Items.Clear();
        cmbQueueRegion.Items.Clear();

        foreach (DataRow row in regions.Rows)
        {
            int id = Convert.ToInt32(row["region_id"]);
            string label = $"{row["region_code"]} - {row["region_name"]}";
            cmbSearchRegion.Items.Add(new ComboItem(id, label));
            cmbPlayerRegion.Items.Add(new ComboItem(id, label));
            cmbQueueRegion.Items.Add(new ComboItem(id, label));
        }
        if (cmbSearchRegion.Items.Count > 0) cmbSearchRegion.SelectedIndex = 0;
        if (cmbPlayerRegion.Items.Count > 0) cmbPlayerRegion.SelectedIndex = 0;
        if (cmbQueueRegion.Items.Count > 0) cmbQueueRegion.SelectedIndex = 0;

        var roles = DbHelper.ExecuteQuery("SELECT role_id, role_code FROM roles ORDER BY role_id");
        cmbPrimaryRole.Items.Clear();
        cmbSecondaryRole.Items.Clear();
        cmbQueuePrimary.Items.Clear();
        cmbQueueSecondary.Items.Clear();

        foreach (DataRow row in roles.Rows)
        {
            int id = Convert.ToInt32(row["role_id"]);
            string code = row["role_code"].ToString() ?? "";
            cmbPrimaryRole.Items.Add(new ComboItem(id, code));
            cmbSecondaryRole.Items.Add(new ComboItem(id, code));
            cmbQueuePrimary.Items.Add(new ComboItem(id, code));
            cmbQueueSecondary.Items.Add(new ComboItem(id, code));
        }
        if (cmbPrimaryRole.Items.Count > 0) cmbPrimaryRole.SelectedIndex = 0;
        if (cmbSecondaryRole.Items.Count > 1) cmbSecondaryRole.SelectedIndex = 1;
        if (cmbQueuePrimary.Items.Count > 0) cmbQueuePrimary.SelectedIndex = 0;
        if (cmbQueueSecondary.Items.Count > 1) cmbQueueSecondary.SelectedIndex = 1;

        var modes = DbHelper.ExecuteQuery("SELECT mode_id, mode_name, mode_type FROM game_modes ORDER BY mode_id");
        cmbQueueMode.Items.Clear();
        foreach (DataRow row in modes.Rows)
        {
            int id = Convert.ToInt32(row["mode_id"]);
            string label = $"{row["mode_name"]} ({row["mode_type"]})";
            cmbQueueMode.Items.Add(new ComboItem(id, label));
        }
        if (cmbQueueMode.Items.Count > 0) cmbQueueMode.SelectedIndex = 0;

        LoadPlayerCombos();
    }

    private void LoadPlayerCombos()
    {
        var players = DbHelper.ExecuteQuery(
            "SELECT p.player_id, p.riot_id, p.mmr, r.rank_name FROM players p JOIN ranks r ON r.rank_id = p.rank_id ORDER BY p.player_id"
        );
        cmbQueuePlayer.Items.Clear();
        cmbPenaltyPlayer.Items.Clear();

        foreach (DataRow row in players.Rows)
        {
            int id = Convert.ToInt32(row["player_id"]);
            string label = $"{row["riot_id"]} ({row["rank_name"]} - {row["mmr"]} MMR)";
            cmbQueuePlayer.Items.Add(new ComboItem(id, label));
            cmbPenaltyPlayer.Items.Add(new ComboItem(id, label));
        }
        if (cmbQueuePlayer.Items.Count > 0) cmbQueuePlayer.SelectedIndex = 0;
        if (cmbPenaltyPlayer.Items.Count > 0) cmbPenaltyPlayer.SelectedIndex = 0;
    }

    private void LoadPlayers()
    {
        string search = txtSearchPlayer.Text.Trim();
        int regionId = (cmbSearchRegion.SelectedItem as ComboItem)?.Id ?? 0;

        const string sql = @"
            SELECT p.player_id,
                   p.riot_id,
                   p.email,
                   reg.region_code AS region,
                   p.account_level AS level,
                   p.mmr,
                   rk.rank_name AS rank,
                   p.lp,
                   r1.role_code AS primary_role,
                   r2.role_code AS secondary_role,
                   p.wins,
                   p.losses,
                   p.region_id,
                   p.primary_role_id,
                   p.secondary_role_id
            FROM players p
            JOIN regions reg ON reg.region_id = p.region_id
            JOIN ranks rk    ON rk.rank_id = p.rank_id
            JOIN roles r1    ON r1.role_id = p.primary_role_id
            JOIN roles r2    ON r2.role_id = p.secondary_role_id
            WHERE (@search = '' OR p.riot_id ILIKE @pattern OR p.email ILIKE @pattern)
              AND (@region_id = 0 OR p.region_id = @region_id)
            ORDER BY p.player_id";

        var dt = DbHelper.ExecuteQuery(
            sql,
            new NpgsqlParameter("@search", search),
            new NpgsqlParameter("@pattern", $"%{search}%"),
            new NpgsqlParameter("@region_id", regionId)
        );
        dgvPlayers.DataSource = dt;

        HideColumn(dgvPlayers, "region_id");
        HideColumn(dgvPlayers, "primary_role_id");
        HideColumn(dgvPlayers, "secondary_role_id");
    }

    private void DgvPlayers_CellClick(object? sender, DataGridViewCellEventArgs e)
    {
        if (e.RowIndex < 0) return;
        var row = dgvPlayers.Rows[e.RowIndex];

        selectedPlayerId = Convert.ToInt32(row.Cells["player_id"].Value);
        txtRiotId.Text = row.Cells["riot_id"].Value?.ToString() ?? "";
        txtEmail.Text = row.Cells["email"].Value?.ToString() ?? "";
        numLevel.Value = ClampNumeric(numLevel, Convert.ToInt32(row.Cells["level"].Value));
        numMmr.Value = ClampNumeric(numMmr, Convert.ToInt32(row.Cells["mmr"].Value));
        numLp.Value = ClampNumeric(numLp, Convert.ToInt32(row.Cells["lp"].Value));

        SelectComboById(cmbPlayerRegion, Convert.ToInt32(row.Cells["region_id"].Value));
        SelectComboById(cmbPrimaryRole, Convert.ToInt32(row.Cells["primary_role_id"].Value));
        SelectComboById(cmbSecondaryRole, Convert.ToInt32(row.Cells["secondary_role_id"].Value));
    }

    private void BtnAddPlayer_Click(object? sender, EventArgs e)
    {
        try
        {
            if (string.IsNullOrWhiteSpace(txtRiotId.Text) || string.IsNullOrWhiteSpace(txtEmail.Text))
            {
                MessageBox.Show("Riot ID ve e-posta alanları boş bırakılamaz.", "Uyarı", MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return;
            }

            int mmr = (int)numMmr.Value;
            int rankId = FindRankIdForMmr(mmr);

            const string sql = @"
                INSERT INTO players (riot_id, email, region_id, account_level, mmr, rank_id, lp, primary_role_id, secondary_role_id)
                VALUES (@riot_id, @email, @region_id, @level, @mmr, @rank_id, @lp, @prim, @sec)";

            DbHelper.ExecuteNonQuery(
                sql,
                new NpgsqlParameter("@riot_id", txtRiotId.Text.Trim()),
                new NpgsqlParameter("@email", txtEmail.Text.Trim()),
                new NpgsqlParameter("@region_id", ((ComboItem)cmbPlayerRegion.SelectedItem!).Id),
                new NpgsqlParameter("@level", (int)numLevel.Value),
                new NpgsqlParameter("@mmr", mmr),
                new NpgsqlParameter("@rank_id", rankId),
                new NpgsqlParameter("@lp", (int)numLp.Value),
                new NpgsqlParameter("@prim", ((ComboItem)cmbPrimaryRole.SelectedItem!).Id),
                new NpgsqlParameter("@sec", ((ComboItem)cmbSecondaryRole.SelectedItem!).Id)
            );

            MessageBox.Show("Yeni oyuncu başarıyla eklendi.", "Bilgi", MessageBoxButtons.OK, MessageBoxIcon.Information);
            ClearPlayerForm();
            LoadPlayers();
            LoadPlayerCombos();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnUpdatePlayer_Click(object? sender, EventArgs e)
    {
        if (selectedPlayerId == null)
        {
            MessageBox.Show("Güncellemek için tablodan bir oyuncu seçin.", "Uyarı", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }

        try
        {
            const string sql = @"
                UPDATE players
                SET riot_id = @riot_id,
                    email = @email,
                    region_id = @region_id,
                    account_level = @level,
                    mmr = @mmr,
                    lp = @lp,
                    primary_role_id = @prim,
                    secondary_role_id = @sec
                WHERE player_id = @id";

            DbHelper.ExecuteNonQuery(
                sql,
                new NpgsqlParameter("@riot_id", txtRiotId.Text.Trim()),
                new NpgsqlParameter("@email", txtEmail.Text.Trim()),
                new NpgsqlParameter("@region_id", ((ComboItem)cmbPlayerRegion.SelectedItem!).Id),
                new NpgsqlParameter("@level", (int)numLevel.Value),
                new NpgsqlParameter("@mmr", (int)numMmr.Value),
                new NpgsqlParameter("@lp", (int)numLp.Value),
                new NpgsqlParameter("@prim", ((ComboItem)cmbPrimaryRole.SelectedItem!).Id),
                new NpgsqlParameter("@sec", ((ComboItem)cmbSecondaryRole.SelectedItem!).Id),
                new NpgsqlParameter("@id", selectedPlayerId.Value)
            );

            MessageBox.Show("Oyuncu güncellendi. (MMR değiştiyse rank ve geçmiş trigger ile otomatik işlendi.)", "Bilgi", MessageBoxButtons.OK, MessageBoxIcon.Information);
            LoadPlayers();
            LoadPlayerCombos();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnDeletePlayer_Click(object? sender, EventArgs e)
    {
        if (selectedPlayerId == null)
        {
            MessageBox.Show("Silmek için tablodan bir oyuncu seçin.", "Uyarı", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }

        var confirm = MessageBox.Show(
            $"Seçili oyuncuyu ({txtRiotId.Text}) silmek istediğinize emin misiniz?",
            "Silme Onayı",
            MessageBoxButtons.YesNo,
            MessageBoxIcon.Question
        );
        if (confirm != DialogResult.Yes) return;

        try
        {
            DbHelper.ExecuteNonQuery("DELETE FROM players WHERE player_id = @id", new NpgsqlParameter("@id", selectedPlayerId.Value));
            MessageBox.Show("Oyuncu silindi.", "Bilgi", MessageBoxButtons.OK, MessageBoxIcon.Information);
            ClearPlayerForm();
            LoadPlayers();
            LoadPlayerCombos();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void ClearPlayerForm()
    {
        selectedPlayerId = null;
        txtRiotId.Clear();
        txtEmail.Clear();
        numLevel.Value = 30;
        numMmr.Value = 1350;
        numLp.Value = 0;
    }

    private int FindRankIdForMmr(int mmr)
    {
        var result = DbHelper.ExecuteScalar(
            "SELECT rank_id FROM ranks WHERE @mmr BETWEEN min_mmr AND max_mmr ORDER BY rank_order LIMIT 1",
            new NpgsqlParameter("@mmr", mmr)
        );
        if (result != null && result != DBNull.Value)
            return Convert.ToInt32(result);

        var fallback = DbHelper.ExecuteScalar("SELECT rank_id FROM ranks ORDER BY rank_order DESC LIMIT 1");
        return Convert.ToInt32(fallback);
    }

    private void LoadQueue()
    {
        if (cmbQueueMode.SelectedItem is not ComboItem mode || cmbQueueRegion.SelectedItem is not ComboItem region)
            return;

        const string sql = @"
            SELECT mq.queue_id,
                   p.riot_id,
                   rk.rank_name AS rank,
                   mq.entry_mmr,
                   mq.current_mmr_range,
                   r1.role_code AS primary_role,
                   r2.role_code AS secondary_role,
                   mq.allow_secondary_role,
                   GREATEST(0, EXTRACT(EPOCH FROM (CURRENT_TIMESTAMP - mq.entered_at))::INT) AS wait_sec,
                   mq.status
            FROM matchmaking_queue mq
            JOIN players p ON p.player_id = mq.player_id
            JOIN ranks rk  ON rk.rank_id = p.rank_id
            JOIN roles r1  ON r1.role_id = mq.primary_role_id
            JOIN roles r2  ON r2.role_id = mq.secondary_role_id
            WHERE mq.mode_id = @mode_id
              AND mq.region_id = @region_id
              AND mq.status = 'WAITING'
            ORDER BY mq.entered_at ASC";

        dgvQueue.DataSource = DbHelper.ExecuteQuery(
            sql,
            new NpgsqlParameter("@mode_id", mode.Id),
            new NpgsqlParameter("@region_id", region.Id)
        );
    }

    private void BtnEnqueue_Click(object? sender, EventArgs e)
    {
        if (cmbQueueMode.SelectedItem is not ComboItem mode ||
            cmbQueueRegion.SelectedItem is not ComboItem region ||
            cmbQueuePlayer.SelectedItem is not ComboItem player ||
            cmbQueuePrimary.SelectedItem is not ComboItem prim ||
            cmbQueueSecondary.SelectedItem is not ComboItem sec)
            return;

        try
        {
            const string sql = @"
                INSERT INTO matchmaking_queue (player_id, mode_id, region_id, primary_role_id, secondary_role_id, entry_mmr)
                VALUES (@pid, @mid, @rid, @r1, @r2, 0)";

            DbHelper.ExecuteNonQuery(
                sql,
                new NpgsqlParameter("@pid", player.Id),
                new NpgsqlParameter("@mid", mode.Id),
                new NpgsqlParameter("@rid", region.Id),
                new NpgsqlParameter("@r1", prim.Id),
                new NpgsqlParameter("@r2", sec.Id)
            );

            MessageBox.Show("Oyuncu kuyruğa eklendi.", "Bilgi", MessageBoxButtons.OK, MessageBoxIcon.Information);
            LoadQueue();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnCancelQueue_Click(object? sender, EventArgs e)
    {
        if (dgvQueue.CurrentRow == null)
        {
            MessageBox.Show("İptal etmek için kuyruktan bir satır seçin.", "Uyarı", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }

        try
        {
            int queueId = Convert.ToInt32(dgvQueue.CurrentRow.Cells["queue_id"].Value);
            DbHelper.ExecuteNonQuery(
                "UPDATE matchmaking_queue SET status = 'CANCELLED' WHERE queue_id = @qid",
                new NpgsqlParameter("@qid", queueId)
            );
            LoadQueue();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnQueueStatus_Click(object? sender, EventArgs e)
    {
        if (cmbQueueMode.SelectedItem is not ComboItem mode || cmbQueueRegion.SelectedItem is not ComboItem region)
            return;

        try
        {
            lblQueueOutputTitle.Text = "Fonksiyon 4 Çıktısı — fn_get_queue_status(mode_id, region_id):";
            dgvQueueOutput.DataSource = DbHelper.ExecuteQuery(
                "SELECT * FROM fn_get_queue_status(@mid, @rid)",
                new NpgsqlParameter("@mid", mode.Id),
                new NpgsqlParameter("@rid", region.Id)
            );
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnExpandRanges_Click(object? sender, EventArgs e)
    {
        if (cmbQueueMode.SelectedItem is not ComboItem mode || cmbQueueRegion.SelectedItem is not ComboItem region)
            return;

        try
        {
            lblQueueOutputTitle.Text = "Fonksiyon 1 Çıktısı — fn_expand_queue_ranges(mode_id, region_id):";
            dgvQueueOutput.DataSource = DbHelper.ExecuteQuery(
                "SELECT * FROM fn_expand_queue_ranges(@mid, @rid)",
                new NpgsqlParameter("@mid", mode.Id),
                new NpgsqlParameter("@rid", region.Id)
            );
            LoadQueue();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnRunMatchmaking_Click(object? sender, EventArgs e)
    {
        if (cmbQueueMode.SelectedItem is not ComboItem mode || cmbQueueRegion.SelectedItem is not ComboItem region)
            return;

        try
        {
            lblQueueOutputTitle.Text = "Fonksiyon 2 Çıktısı — fn_run_matchmaking(mode_id, region_id):";
            var dt = DbHelper.ExecuteQuery(
                "SELECT * FROM fn_run_matchmaking(@mid, @rid)",
                new NpgsqlParameter("@mid", mode.Id),
                new NpgsqlParameter("@rid", region.Id)
            );
            dgvQueueOutput.DataSource = dt;
            LoadQueue();

            if (dt.Rows.Count > 0)
            {
                string msg = dt.Rows[0]["message"]?.ToString() ?? "";
                bool created = dt.Rows[0]["created_match_id"] != DBNull.Value;
                MessageBox.Show(
                    msg,
                    created ? "Eşleştirme Başarılı" : "Eşleştirme Durumu",
                    MessageBoxButtons.OK,
                    created ? MessageBoxIcon.Information : MessageBoxIcon.Warning
                );
            }
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void LoadMatches()
    {
        const string sql = @"
            SELECT m.match_id,
                   gm.mode_name,
                   gm.mode_type,
                   mp.map_name,
                   reg.region_code AS region,
                   m.avg_mmr,
                   m.status,
                   CASE
                       WHEN m.winning_team = 1 THEN 'Blue (1)'
                       WHEN m.winning_team = 2 THEN 'Red (2)'
                       ELSE '-'
                   END AS winner,
                   m.started_at,
                   m.ended_at
            FROM matches m
            JOIN game_modes gm ON gm.mode_id = m.mode_id
            JOIN maps mp       ON mp.map_id = m.map_id
            JOIN regions reg   ON reg.region_id = m.region_id
            ORDER BY m.match_id DESC";

        dgvMatches.DataSource = DbHelper.ExecuteQuery(sql);

        if (dgvMatches.Rows.Count > 0)
        {
            selectedMatchId = Convert.ToInt32(dgvMatches.Rows[0].Cells["match_id"].Value);
            LoadMatchPlayers(selectedMatchId.Value);
        }
        else
        {
            selectedMatchId = null;
            dgvMatchPlayers.DataSource = null;
        }
    }

    private void DgvMatches_CellClick(object? sender, DataGridViewCellEventArgs e)
    {
        if (e.RowIndex < 0) return;
        selectedMatchId = Convert.ToInt32(dgvMatches.Rows[e.RowIndex].Cells["match_id"].Value);
        LoadMatchPlayers(selectedMatchId.Value);
    }

    private void LoadMatchPlayers(int matchId)
    {
        const string sql = @"
            SELECT CASE WHEN mp.team_no = 1 THEN 'Blue (1)' ELSE 'Red (2)' END AS team,
                   p.riot_id,
                   r.role_code AS assigned_role,
                   COALESCE(c.champion_name, '-') AS champion,
                   mp.pre_match_mmr,
                   mp.mmr_change,
                   mp.lp_change,
                   mp.queue_wait_sec
            FROM match_players mp
            JOIN players p    ON p.player_id = mp.player_id
            JOIN roles r      ON r.role_id = mp.assigned_role_id
            LEFT JOIN champions c ON c.champion_id = mp.champion_id
            WHERE mp.match_id = @match_id
            ORDER BY mp.team_no, mp.assigned_role_id";

        dgvMatchPlayers.DataSource = DbHelper.ExecuteQuery(sql, new NpgsqlParameter("@match_id", matchId));
    }

    private void CompleteSelectedMatch(int winningTeam)
    {
        if (selectedMatchId == null)
        {
            MessageBox.Show("Sonuçlandırmak için bir maç seçin.", "Uyarı", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }

        try
        {
            var dt = DbHelper.ExecuteQuery(
                "SELECT * FROM fn_complete_match(@mid, @team)",
                new NpgsqlParameter("@mid", selectedMatchId.Value),
                new NpgsqlParameter("@team", winningTeam)
            );

            var lines = new List<string> { $"Maç #{selectedMatchId.Value} tamamlandı! (Kazanan: Takım {winningTeam})", "" };
            foreach (DataRow row in dt.Rows)
            {
                lines.Add($"{row["player_riot_id"]}: {row["old_mmr"]} -> {row["new_mmr"]} MMR ({row["new_rank"]}), LP: {row["lp_change"]}");
            }

            MessageBox.Show(string.Join(Environment.NewLine, lines), "Maç Sonucu (fn_complete_match)", MessageBoxButtons.OK, MessageBoxIcon.Information);
            LoadMatches();
            LoadPlayers();
            LoadPenaltiesAndHistory();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnDeleteMatch_Click(object? sender, EventArgs e)
    {
        if (selectedMatchId == null) return;

        var confirm = MessageBox.Show($"Maç #{selectedMatchId.Value} kaydını silmek istiyor musunuz?", "Onay", MessageBoxButtons.YesNo, MessageBoxIcon.Question);
        if (confirm != DialogResult.Yes) return;

        try
        {
            DbHelper.ExecuteNonQuery("DELETE FROM matches WHERE match_id = @id", new NpgsqlParameter("@id", selectedMatchId.Value));
            LoadMatches();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void LoadPenaltiesAndHistory()
    {
        const string penSql = @"
            SELECT qp.penalty_id,
                   p.riot_id,
                   qp.penalty_type,
                   qp.reason,
                   qp.lp_deduction,
                   qp.starts_at,
                   qp.expires_at,
                   qp.is_active
            FROM queue_penalties qp
            JOIN players p ON p.player_id = qp.player_id
            ORDER BY qp.penalty_id DESC";

        dgvPenalties.DataSource = DbHelper.ExecuteQuery(penSql);

        const string histSql = @"
            SELECT h.history_id,
                   p.riot_id,
                   h.match_id,
                   h.old_mmr,
                   h.new_mmr,
                   r1.rank_name AS old_rank,
                   r2.rank_name AS new_rank,
                   h.changed_at
            FROM mmr_history h
            JOIN players p ON p.player_id = h.player_id
            JOIN ranks r1  ON r1.rank_id = h.old_rank_id
            JOIN ranks r2  ON r2.rank_id = h.new_rank_id
            ORDER BY h.history_id DESC";

        dgvMmrHistory.DataSource = DbHelper.ExecuteQuery(histSql);
    }

    private void BtnAddPenalty_Click(object? sender, EventArgs e)
    {
        if (cmbPenaltyPlayer.SelectedItem is not ComboItem player) return;

        try
        {
            const string sql = @"
                INSERT INTO queue_penalties (player_id, penalty_type, reason, lp_deduction, expires_at, is_active)
                VALUES (@pid, @ptype, @reason, @lp, CURRENT_TIMESTAMP + (@mins || ' minutes')::INTERVAL, TRUE)";

            DbHelper.ExecuteNonQuery(
                sql,
                new NpgsqlParameter("@pid", player.Id),
                new NpgsqlParameter("@ptype", cmbPenaltyType.SelectedItem?.ToString() ?? "DODGE_LOCKOUT"),
                new NpgsqlParameter("@reason", txtPenaltyReason.Text.Trim()),
                new NpgsqlParameter("@lp", (int)numPenaltyLp.Value),
                new NpgsqlParameter("@mins", (int)numPenaltyMinutes.Value)
            );

            MessageBox.Show("Ceza eklendi. Oyuncu kuyruktaysa trigger tarafından iptal edildi ve LP kesildi.", "Bilgi", MessageBoxButtons.OK, MessageBoxIcon.Information);
            LoadPenaltiesAndHistory();
            LoadPlayers();
            LoadQueue();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void BtnDeletePenalty_Click(object? sender, EventArgs e)
    {
        if (dgvPenalties.CurrentRow == null) return;

        try
        {
            int penaltyId = Convert.ToInt32(dgvPenalties.CurrentRow.Cells["penalty_id"].Value);
            DbHelper.ExecuteNonQuery("DELETE FROM queue_penalties WHERE penalty_id = @id", new NpgsqlParameter("@id", penaltyId));
            LoadPenaltiesAndHistory();
        }
        catch (Exception ex)
        {
            ShowError(ex);
        }
    }

    private void LoadGameModes()
    {
        const string sql = @"
            SELECT gm.mode_id,
                   gm.mode_name,
                   gm.mode_type,
                   m.map_name,
                   gm.team_size,
                   gm.base_mmr_range,
                   gm.expand_per_sec,
                   gm.max_mmr_range,
                   gm.uses_role_select,
                   rm.min_account_level,
                   rm.max_rank_tier_diff,
                   rm.base_lp_gain,
                   cm.allow_mirror_match,
                   cm.is_random_champion
            FROM game_modes gm
            JOIN maps m ON m.map_id = gm.map_id
            LEFT JOIN ranked_modes rm ON rm.mode_id = gm.mode_id
            LEFT JOIN casual_modes cm ON cm.mode_id = gm.mode_id
            ORDER BY gm.mode_id";

        dgvModes.DataSource = DbHelper.ExecuteQuery(sql);
    }

    private static void SelectComboById(ComboBox combo, int id)
    {
        for (int i = 0; i < combo.Items.Count; i++)
        {
            if (combo.Items[i] is ComboItem item && item.Id == id)
            {
                combo.SelectedIndex = i;
                return;
            }
        }
    }

    private static decimal ClampNumeric(NumericUpDown control, int value)
    {
        if (value < control.Minimum) return control.Minimum;
        if (value > control.Maximum) return control.Maximum;
        return value;
    }

    private static void HideColumn(DataGridView grid, string colName)
    {
        if (grid.Columns[colName] is DataGridViewColumn col)
            col.Visible = false;
    }

    private static void ShowError(Exception ex)
    {
        if (ex is PostgresException pgEx)
        {
            MessageBox.Show(pgEx.MessageText, "Veritabanı Kuralı / Hata", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }

        MessageBox.Show(ex.Message, "Hata", MessageBoxButtons.OK, MessageBoxIcon.Error);
    }
}
