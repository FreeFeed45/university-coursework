using System.Data;
using Npgsql;

namespace GameMatchmakingApp;

public static class DbHelper
{
    public static string ConnectionString { get; set; } = string.Empty;

    public static void SetConnection(string host, string port, string database, string username, string password)
    {
        var builder = new NpgsqlConnectionStringBuilder
        {
            Host = host,
            Port = int.Parse(port),
            Database = database,
            Username = username,
            Password = password
        };
        ConnectionString = builder.ConnectionString;
    }

    public static void TestConnection()
    {
        using var conn = new NpgsqlConnection(ConnectionString);
        conn.Open();
    }

    public static DataTable ExecuteQuery(string sql, params NpgsqlParameter[] parameters)
    {
        using var conn = new NpgsqlConnection(ConnectionString);
        conn.Open();
        using var cmd = new NpgsqlCommand(sql, conn);
        if (parameters.Length > 0)
            cmd.Parameters.AddRange(parameters);

        using var adapter = new NpgsqlDataAdapter(cmd);
        var table = new DataTable();
        adapter.Fill(table);
        return table;
    }

    public static int ExecuteNonQuery(string sql, params NpgsqlParameter[] parameters)
    {
        using var conn = new NpgsqlConnection(ConnectionString);
        conn.Open();
        using var cmd = new NpgsqlCommand(sql, conn);
        if (parameters.Length > 0)
            cmd.Parameters.AddRange(parameters);

        return cmd.ExecuteNonQuery();
    }

    public static object? ExecuteScalar(string sql, params NpgsqlParameter[] parameters)
    {
        using var conn = new NpgsqlConnection(ConnectionString);
        conn.Open();
        using var cmd = new NpgsqlCommand(sql, conn);
        if (parameters.Length > 0)
            cmd.Parameters.AddRange(parameters);

        return cmd.ExecuteScalar();
    }
}
