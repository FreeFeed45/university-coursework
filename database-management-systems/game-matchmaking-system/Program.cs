namespace GameMatchmakingApp;

internal static class Program
{
    [STAThread]
    private static void Main()
    {
        ApplicationConfiguration.Initialize();

        using var connectForm = new ConnectForm();
        if (connectForm.ShowDialog() == DialogResult.OK)
        {
            Application.Run(new MainForm());
        }
    }
}
