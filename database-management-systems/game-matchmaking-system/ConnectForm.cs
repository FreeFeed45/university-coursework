using Npgsql;

namespace GameMatchmakingApp;

public class ConnectForm : Form
{
    private readonly TextBox txtHost = new() { Text = "localhost" };
    private readonly TextBox txtPort = new() { Text = "5432" };
    private readonly TextBox txtDatabase = new() { Text = "game_matchmaking_db" };
    private readonly TextBox txtUser = new() { Text = "postgres" };
    private readonly TextBox txtPassword = new() { UseSystemPasswordChar = true };
    private readonly Button btnConnect = new() { Text = "Bağlan", Width = 110, Height = 34 };
    private readonly Label lblError = new() { ForeColor = Color.Firebrick, AutoSize = true };

    public ConnectForm()
    {
        Text = "PostgreSQL Bağlantısı - LoL Matchmaking";
        Size = new Size(420, 310);
        StartPosition = FormStartPosition.CenterScreen;
        FormBorderStyle = FormBorderStyle.FixedDialog;
        MaximizeBox = false;
        MinimizeBox = false;
        Font = new Font("Segoe UI", 9.5f);

        var layout = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            Padding = new Padding(18),
            ColumnCount = 2,
            RowCount = 7
        };
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 115));
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));

        AddRow(layout, 0, "Sunucu (Host):", txtHost);
        AddRow(layout, 1, "Port:", txtPort);
        AddRow(layout, 2, "Veritabanı:", txtDatabase);
        AddRow(layout, 3, "Kullanıcı:", txtUser);
        AddRow(layout, 4, "Şifre:", txtPassword);

        var btnPanel = new FlowLayoutPanel
        {
            Dock = DockStyle.Fill,
            FlowDirection = FlowDirection.RightToLeft,
            Padding = new Padding(0, 6, 0, 0)
        };
        btnConnect.BackColor = Color.FromArgb(30, 64, 120);
        btnConnect.ForeColor = Color.White;
        btnConnect.FlatStyle = FlatStyle.Flat;
        btnConnect.Click += BtnConnect_Click;
        btnPanel.Controls.Add(btnConnect);

        layout.Controls.Add(btnPanel, 0, 5);
        layout.SetColumnSpan(btnPanel, 2);

        layout.Controls.Add(lblError, 0, 6);
        layout.SetColumnSpan(lblError, 2);

        Controls.Add(layout);
        AcceptButton = btnConnect;
        Shown += (_, _) => txtPassword.Focus();
    }

    private static void AddRow(TableLayoutPanel layout, int row, string labelText, TextBox box)
    {
        var lbl = new Label
        {
            Text = labelText,
            Anchor = AnchorStyles.Left,
            AutoSize = true
        };
        box.Dock = DockStyle.Fill;
        layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 36));
        layout.Controls.Add(lbl, 0, row);
        layout.Controls.Add(box, 1, row);
    }

    private void BtnConnect_Click(object? sender, EventArgs e)
    {
        lblError.Text = string.Empty;
        try
        {
            DbHelper.SetConnection(
                txtHost.Text.Trim(),
                txtPort.Text.Trim(),
                txtDatabase.Text.Trim(),
                txtUser.Text.Trim(),
                txtPassword.Text
            );
            DbHelper.TestConnection();
            DialogResult = DialogResult.OK;
            Close();
        }
        catch (PostgresException ex)
        {
            lblError.Text = "Bağlantı hatası: " + ex.MessageText;
        }
        catch (Exception ex)
        {
            lblError.Text = "Hata: " + ex.Message;
        }
    }
}
