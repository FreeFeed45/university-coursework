# Oyun Eşleştirme Sistemi (LoL Matchmaking)

League of Legends mekaniği temel alınarak **PostgreSQL (Database-First)** ve **C# (.NET 9 Windows Forms + Npgsql)** ile geliştirilen oyun eşleştirme ve yönetim uygulamasıdır.

## Özellikler
- **16 Tablolu İlişkisel Şema:** Bölgeler, ligler, roller, haritalar, şampiyonlar, oyun modları, oyuncular, cezalar, partiler, eşleştirme kuyruğu, maçlar ve MMR geçmişi.
- **Kalıtım (Genelleme / Uzmanlaşma):** `game_modes` üst tablosundan türeyen `ranked_modes` ve `casual_modes` ayrık alt tabloları.
- **4 Saklı Yordam / İşlev:**
  - `fn_expand_queue_ranges`: Bekleme süresi ve kuyruk yoğunluğuna göre MMR arama aralığını genişletir, 45 sn üzeri bekleyenlerde ikincil rolü açar.
  - `fn_run_matchmaking`: Rol bazlı (TOP, JUNGLE, MID, ADC, SUPPORT) ve MMR dengeli eşleştirme yaparak maç oluşturur.
  - `fn_complete_match`: Maçı sonuçlandırır, kazanan ve kaybeden takımların MMR/LP değerlerini günceller.
  - `fn_get_queue_status`: Rol bazında canlı kuyruk istatistiklerini döndürür.
- **4 Tetikleyici (Trigger):**
  - `trg_mode_inheritance_check`: `ranked_modes` için ayrık kalıtım kontrolü.
  - `trg_queue_entry_validation`: Kuyruk girişinde aktif ceza, mükerrer kayıt ve dereceli mod seviye (30) kontrolü.
  - `trg_player_mmr_rank_update`: MMR değişiminde otomatik lig güncelleme ve `mmr_history` kaydı.
  - `trg_penalty_cancel_queue`: Ceza eklendiğinde bekleyen kuyruk kaydını iptal etme ve LP düşme.

## Kurulum ve Çalıştırma
1. PostgreSQL üzerinde `game_matchmaking_db` veritabanını oluşturun.
2. `sql/database_full.sql` dosyasını bu veritabanında çalıştırın.
3. C# uygulamasını çalıştırıp bağlantı ekranında PostgreSQL şifrenizi girin:

```bash
dotnet run
```
