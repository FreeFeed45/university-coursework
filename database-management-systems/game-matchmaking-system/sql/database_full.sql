CREATE TABLE IF NOT EXISTS regions (
    region_id     SERIAL PRIMARY KEY,
    region_code   VARCHAR(10) NOT NULL UNIQUE,
    region_name   VARCHAR(50) NOT NULL,
    server_host   VARCHAR(100) NOT NULL,
    max_ping_ms   INT NOT NULL DEFAULT 120 CHECK (max_ping_ms > 0)
);

CREATE TABLE IF NOT EXISTS ranks (
    rank_id       SERIAL PRIMARY KEY,
    rank_name     VARCHAR(30) NOT NULL UNIQUE,
    min_mmr       INT NOT NULL CHECK (min_mmr >= 0),
    max_mmr       INT NOT NULL,
    rank_order    INT NOT NULL UNIQUE,
    CHECK (min_mmr <= max_mmr)
);

CREATE TABLE IF NOT EXISTS roles (
    role_id       SERIAL PRIMARY KEY,
    role_code     VARCHAR(15) NOT NULL UNIQUE,
    role_name     VARCHAR(30) NOT NULL
);

CREATE TABLE IF NOT EXISTS maps (
    map_id        SERIAL PRIMARY KEY,
    map_name      VARCHAR(60) NOT NULL UNIQUE,
    max_players   INT NOT NULL CHECK (max_players > 0),
    is_active     BOOLEAN NOT NULL DEFAULT TRUE
);

CREATE TABLE IF NOT EXISTS champions (
    champion_id      SERIAL PRIMARY KEY,
    champion_name    VARCHAR(50) NOT NULL UNIQUE,
    default_role_id  INT NOT NULL REFERENCES roles(role_id),
    difficulty       SMALLINT NOT NULL CHECK (difficulty BETWEEN 1 AND 3),
    is_enabled       BOOLEAN NOT NULL DEFAULT TRUE
);

CREATE TABLE IF NOT EXISTS game_modes (
    mode_id           SERIAL PRIMARY KEY,
    mode_name         VARCHAR(50) NOT NULL UNIQUE,
    map_id            INT NOT NULL REFERENCES maps(map_id),
    team_size         SMALLINT NOT NULL CHECK (team_size > 0),
    mode_type         VARCHAR(10) NOT NULL CHECK (mode_type IN ('RANKED', 'CASUAL')),
    base_mmr_range    INT NOT NULL DEFAULT 100 CHECK (base_mmr_range > 0),
    expand_per_sec    NUMERIC(5,2) NOT NULL DEFAULT 3.00 CHECK (expand_per_sec >= 0),
    max_mmr_range     INT NOT NULL DEFAULT 500,
    uses_role_select  BOOLEAN NOT NULL DEFAULT TRUE,
    CHECK (max_mmr_range >= base_mmr_range)
);

CREATE TABLE IF NOT EXISTS ranked_modes (
    mode_id             INT PRIMARY KEY REFERENCES game_modes(mode_id) ON DELETE CASCADE,
    min_account_level   INT NOT NULL DEFAULT 30 CHECK (min_account_level >= 1),
    max_party_size      SMALLINT NOT NULL DEFAULT 2 CHECK (max_party_size >= 1),
    max_rank_tier_diff  SMALLINT NOT NULL DEFAULT 1 CHECK (max_rank_tier_diff >= 0),
    base_lp_gain        INT NOT NULL DEFAULT 25 CHECK (base_lp_gain > 0),
    decay_days          INT NOT NULL DEFAULT 28 CHECK (decay_days >= 0)
);

CREATE TABLE IF NOT EXISTS casual_modes (
    mode_id             INT PRIMARY KEY REFERENCES game_modes(mode_id) ON DELETE CASCADE,
    allow_mirror_match  BOOLEAN NOT NULL DEFAULT FALSE,
    is_random_champion  BOOLEAN NOT NULL DEFAULT FALSE,
    allow_bot_fill      BOOLEAN NOT NULL DEFAULT FALSE,
    max_party_size      SMALLINT NOT NULL DEFAULT 5 CHECK (max_party_size >= 1)
);

CREATE TABLE IF NOT EXISTS players (
    player_id          SERIAL PRIMARY KEY,
    riot_id            VARCHAR(40) NOT NULL UNIQUE,
    email              VARCHAR(100) NOT NULL UNIQUE,
    region_id          INT NOT NULL REFERENCES regions(region_id),
    account_level      INT NOT NULL DEFAULT 30 CHECK (account_level >= 1),
    mmr                INT NOT NULL DEFAULT 1200 CHECK (mmr >= 0),
    rank_id            INT NOT NULL REFERENCES ranks(rank_id),
    lp                 INT NOT NULL DEFAULT 0 CHECK (lp >= 0),
    primary_role_id    INT NOT NULL REFERENCES roles(role_id),
    secondary_role_id  INT NOT NULL REFERENCES roles(role_id),
    total_games        INT NOT NULL DEFAULT 0 CHECK (total_games >= 0),
    wins               INT NOT NULL DEFAULT 0 CHECK (wins >= 0),
    losses             INT NOT NULL DEFAULT 0 CHECK (losses >= 0),
    created_at         TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS queue_penalties (
    penalty_id    SERIAL PRIMARY KEY,
    player_id     INT NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    penalty_type  VARCHAR(20) NOT NULL CHECK (penalty_type IN ('DODGE_LOCKOUT', 'AFK_PENALTY', 'RANKED_BAN')),
    reason        VARCHAR(200) NOT NULL,
    lp_deduction  INT NOT NULL DEFAULT 0 CHECK (lp_deduction >= 0),
    starts_at     TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    expires_at    TIMESTAMP NOT NULL,
    is_active     BOOLEAN NOT NULL DEFAULT TRUE,
    CHECK (expires_at > starts_at)
);

CREATE TABLE IF NOT EXISTS parties (
    party_id          SERIAL PRIMARY KEY,
    leader_player_id  INT NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    mode_id           INT NOT NULL REFERENCES game_modes(mode_id),
    status            VARCHAR(15) NOT NULL DEFAULT 'OPEN'
                      CHECK (status IN ('OPEN', 'IN_QUEUE', 'IN_MATCH', 'DISBANDED')),
    created_at        TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS party_members (
    party_id    INT NOT NULL REFERENCES parties(party_id) ON DELETE CASCADE,
    player_id   INT NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    is_ready    BOOLEAN NOT NULL DEFAULT FALSE,
    joined_at   TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (party_id, player_id)
);

CREATE TABLE IF NOT EXISTS matchmaking_queue (
    queue_id              SERIAL PRIMARY KEY,
    player_id             INT NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    party_id              INT REFERENCES parties(party_id) ON DELETE SET NULL,
    mode_id               INT NOT NULL REFERENCES game_modes(mode_id),
    region_id             INT NOT NULL REFERENCES regions(region_id),
    primary_role_id       INT NOT NULL REFERENCES roles(role_id),
    secondary_role_id     INT NOT NULL REFERENCES roles(role_id),
    entry_mmr             INT NOT NULL CHECK (entry_mmr >= 0),
    current_mmr_range     INT NOT NULL DEFAULT 100 CHECK (current_mmr_range > 0),
    allow_secondary_role  BOOLEAN NOT NULL DEFAULT FALSE,
    entered_at            TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    status                VARCHAR(15) NOT NULL DEFAULT 'WAITING'
                          CHECK (status IN ('WAITING', 'MATCHED', 'CANCELLED', 'EXPIRED'))
);

CREATE TABLE IF NOT EXISTS matches (
    match_id      SERIAL PRIMARY KEY,
    mode_id       INT NOT NULL REFERENCES game_modes(mode_id),
    map_id        INT NOT NULL REFERENCES maps(map_id),
    region_id     INT NOT NULL REFERENCES regions(region_id),
    avg_mmr       INT NOT NULL CHECK (avg_mmr >= 0),
    winning_team  SMALLINT CHECK (winning_team IN (1, 2) OR winning_team IS NULL),
    status        VARCHAR(15) NOT NULL DEFAULT 'CREATED'
                  CHECK (status IN ('CREATED', 'IN_PROGRESS', 'COMPLETED', 'REMADE')),
    started_at    TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    ended_at      TIMESTAMP
);

CREATE TABLE IF NOT EXISTS match_players (
    match_id          INT NOT NULL REFERENCES matches(match_id) ON DELETE CASCADE,
    player_id         INT NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    team_no           SMALLINT NOT NULL CHECK (team_no IN (1, 2)),
    assigned_role_id  INT NOT NULL REFERENCES roles(role_id),
    champion_id       INT REFERENCES champions(champion_id),
    pre_match_mmr     INT NOT NULL CHECK (pre_match_mmr >= 0),
    mmr_change        INT NOT NULL DEFAULT 0,
    lp_change         INT NOT NULL DEFAULT 0,
    kills             INT NOT NULL DEFAULT 0 CHECK (kills >= 0),
    deaths            INT NOT NULL DEFAULT 0 CHECK (deaths >= 0),
    assists           INT NOT NULL DEFAULT 0 CHECK (assists >= 0),
    queue_wait_sec    INT NOT NULL DEFAULT 0 CHECK (queue_wait_sec >= 0),
    PRIMARY KEY (match_id, player_id)
);

CREATE TABLE IF NOT EXISTS mmr_history (
    history_id   SERIAL PRIMARY KEY,
    player_id    INT NOT NULL REFERENCES players(player_id) ON DELETE CASCADE,
    match_id     INT REFERENCES matches(match_id) ON DELETE SET NULL,
    old_mmr      INT NOT NULL,
    new_mmr      INT NOT NULL,
    old_rank_id  INT NOT NULL REFERENCES ranks(rank_id),
    new_rank_id  INT NOT NULL REFERENCES ranks(rank_id),
    changed_at   TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE OR REPLACE FUNCTION tf_check_ranked_mode_inheritance()
RETURNS TRIGGER
LANGUAGE plpgsql
AS $$
DECLARE
    v_mode_type VARCHAR(10);
BEGIN
    SELECT mode_type INTO v_mode_type
    FROM game_modes
    WHERE mode_id = NEW.mode_id;

    IF v_mode_type IS NULL OR v_mode_type <> 'RANKED' THEN
        RAISE EXCEPTION 'Sadece mode_type = RANKED olan modlar ranked_modes tablosuna eklenebilir.';
    END IF;

    IF EXISTS (SELECT 1 FROM casual_modes WHERE mode_id = NEW.mode_id) THEN
        RAISE EXCEPTION 'Bu oyun modu zaten casual_modes tablosunda yer alıyor.';
    END IF;

    RETURN NEW;
END;
$$;

DROP TRIGGER IF EXISTS trg_mode_inheritance_check ON ranked_modes;
CREATE TRIGGER trg_mode_inheritance_check
BEFORE INSERT ON ranked_modes
FOR EACH ROW
EXECUTE FUNCTION tf_check_ranked_mode_inheritance();

CREATE OR REPLACE FUNCTION tf_validate_queue_entry()
RETURNS TRIGGER
LANGUAGE plpgsql
AS $$
DECLARE
    v_player_mmr    INT;
    v_player_level  INT;
    v_prim_role     INT;
    v_sec_role      INT;
    v_mode_type     VARCHAR(10);
    v_base_range    INT;
    v_min_level     INT;
BEGIN
    IF EXISTS (
        SELECT 1 FROM queue_penalties
        WHERE player_id = NEW.player_id
          AND is_active = TRUE
          AND expires_at > CURRENT_TIMESTAMP
    ) THEN
        RAISE EXCEPTION 'Oyuncunun aktif kuyruk cezası bulunduğu için eşleştirmeye katılamaz.';
    END IF;

    IF NEW.status = 'WAITING' AND EXISTS (
        SELECT 1 FROM matchmaking_queue
        WHERE player_id = NEW.player_id
          AND status = 'WAITING'
    ) THEN
        RAISE EXCEPTION 'Bu oyuncu zaten eşleştirme kuyruğunda bekliyor.';
    END IF;

    SELECT mmr, account_level, primary_role_id, secondary_role_id
    INTO v_player_mmr, v_player_level, v_prim_role, v_sec_role
    FROM players
    WHERE player_id = NEW.player_id;

    SELECT mode_type, base_mmr_range
    INTO v_mode_type, v_base_range
    FROM game_modes
    WHERE mode_id = NEW.mode_id;

    IF v_mode_type = 'RANKED' THEN
        SELECT min_account_level INTO v_min_level
        FROM ranked_modes
        WHERE mode_id = NEW.mode_id;

        IF v_min_level IS NOT NULL AND v_player_level < v_min_level THEN
            RAISE EXCEPTION 'Dereceli mod için minimum hesap seviyesi % olmalıdır (mevcut: %).',
                            v_min_level, v_player_level;
        END IF;
    END IF;

    NEW.entry_mmr := v_player_mmr;
    NEW.current_mmr_range := v_base_range;
    IF NEW.primary_role_id IS NULL THEN
        NEW.primary_role_id := v_prim_role;
    END IF;
    IF NEW.secondary_role_id IS NULL THEN
        NEW.secondary_role_id := v_sec_role;
    END IF;

    RETURN NEW;
END;
$$;

DROP TRIGGER IF EXISTS trg_queue_entry_validation ON matchmaking_queue;
CREATE TRIGGER trg_queue_entry_validation
BEFORE INSERT ON matchmaking_queue
FOR EACH ROW
EXECUTE FUNCTION tf_validate_queue_entry();

CREATE OR REPLACE FUNCTION tf_update_rank_and_log_mmr()
RETURNS TRIGGER
LANGUAGE plpgsql
AS $$
DECLARE
    v_new_rank_id   INT;
    v_last_match_id INT;
BEGIN
    IF NEW.mmr IS DISTINCT FROM OLD.mmr THEN
        SELECT rank_id INTO v_new_rank_id
        FROM ranks
        WHERE NEW.mmr BETWEEN min_mmr AND max_mmr
        ORDER BY rank_order ASC
        LIMIT 1;

        IF v_new_rank_id IS NULL THEN
            IF NEW.mmr > (SELECT MAX(max_mmr) FROM ranks) THEN
                SELECT rank_id INTO v_new_rank_id FROM ranks ORDER BY rank_order DESC LIMIT 1;
            ELSE
                SELECT rank_id INTO v_new_rank_id FROM ranks ORDER BY rank_order ASC LIMIT 1;
            END IF;
        END IF;

        NEW.rank_id := v_new_rank_id;

        SELECT mp.match_id INTO v_last_match_id
        FROM match_players mp
        JOIN matches m ON m.match_id = mp.match_id
        WHERE mp.player_id = NEW.player_id
          AND m.status = 'COMPLETED'
          AND m.ended_at >= CURRENT_TIMESTAMP - INTERVAL '5 seconds'
        ORDER BY m.ended_at DESC
        LIMIT 1;

        INSERT INTO mmr_history (player_id, match_id, old_mmr, new_mmr, old_rank_id, new_rank_id)
        VALUES (NEW.player_id, v_last_match_id, OLD.mmr, NEW.mmr, OLD.rank_id, v_new_rank_id);
    END IF;

    RETURN NEW;
END;
$$;

DROP TRIGGER IF EXISTS trg_player_mmr_rank_update ON players;
CREATE TRIGGER trg_player_mmr_rank_update
BEFORE UPDATE OF mmr ON players
FOR EACH ROW
EXECUTE FUNCTION tf_update_rank_and_log_mmr();

CREATE OR REPLACE FUNCTION tf_handle_new_penalty()
RETURNS TRIGGER
LANGUAGE plpgsql
AS $$
BEGIN
    IF NEW.is_active = TRUE THEN
        UPDATE matchmaking_queue
        SET status = 'CANCELLED'
        WHERE player_id = NEW.player_id
          AND status = 'WAITING';

        IF NEW.lp_deduction > 0 THEN
            UPDATE players
            SET lp = GREATEST(0, lp - NEW.lp_deduction)
            WHERE player_id = NEW.player_id;
        END IF;
    END IF;

    RETURN NEW;
END;
$$;

DROP TRIGGER IF EXISTS trg_penalty_cancel_queue ON queue_penalties;
CREATE TRIGGER trg_penalty_cancel_queue
AFTER INSERT ON queue_penalties
FOR EACH ROW
EXECUTE FUNCTION tf_handle_new_penalty();

CREATE OR REPLACE FUNCTION fn_expand_queue_ranges(p_mode_id INT, p_region_id INT)
RETURNS TABLE (
    q_id                INT,
    player_riot_id      VARCHAR,
    wait_seconds        INT,
    old_range           INT,
    new_range           INT,
    secondary_unlocked  BOOLEAN
)
LANGUAGE plpgsql
AS $$
DECLARE
    v_base_range     INT;
    v_expand_rate    NUMERIC(5,2);
    v_max_range      INT;
    v_team_size      SMALLINT;
    v_waiting_count  INT;
    v_crowd_factor   NUMERIC(4,2);
    v_wait_sec       INT;
    v_calc_range     INT;
    v_unlock_sec     BOOLEAN;
    rec              RECORD;
BEGIN
    SELECT gm.base_mmr_range, gm.expand_per_sec, gm.max_mmr_range, gm.team_size
    INTO v_base_range, v_expand_rate, v_max_range, v_team_size
    FROM game_modes gm
    WHERE gm.mode_id = p_mode_id;

    IF NOT FOUND THEN
        RAISE EXCEPTION 'Oyun modu bulunamadı (mode_id = %).', p_mode_id;
    END IF;

    SELECT COUNT(*) INTO v_waiting_count
    FROM matchmaking_queue mq
    WHERE mq.mode_id = p_mode_id
      AND mq.region_id = p_region_id
      AND mq.status = 'WAITING';

    IF v_waiting_count < (v_team_size * 2) THEN
        v_crowd_factor := 1.50;
    ELSE
        v_crowd_factor := 1.00;
    END IF;

    FOR rec IN
        SELECT mq.queue_id, p.riot_id, mq.entered_at, mq.current_mmr_range
        FROM matchmaking_queue mq
        JOIN players p ON p.player_id = mq.player_id
        WHERE mq.mode_id = p_mode_id
          AND mq.region_id = p_region_id
          AND mq.status = 'WAITING'
        ORDER BY mq.entered_at ASC
    LOOP
        v_wait_sec := GREATEST(0, EXTRACT(EPOCH FROM (CURRENT_TIMESTAMP - rec.entered_at))::INT);
        v_calc_range := LEAST(
            v_max_range,
            (v_base_range + ROUND(v_wait_sec * v_expand_rate * v_crowd_factor))::INT
        );
        v_unlock_sec := (v_wait_sec >= 45);

        UPDATE matchmaking_queue mq
        SET current_mmr_range    = v_calc_range,
            allow_secondary_role = v_unlock_sec
        WHERE mq.queue_id = rec.queue_id;

        q_id               := rec.queue_id;
        player_riot_id     := rec.riot_id;
        wait_seconds       := v_wait_sec;
        old_range          := rec.current_mmr_range;
        new_range          := v_calc_range;
        secondary_unlocked := v_unlock_sec;
        RETURN NEXT;
    END LOOP;
END;
$$;

CREATE OR REPLACE FUNCTION fn_run_matchmaking(p_mode_id INT, p_region_id INT)
RETURNS TABLE (
    created_match_id  INT,
    matched_count     INT,
    avg_match_mmr     INT,
    message           TEXT
)
LANGUAGE plpgsql
AS $$
DECLARE
    v_map_id            INT;
    v_team_size         SMALLINT;
    v_uses_role_select  BOOLEAN;
    v_needed            INT;
    v_fill_role_id      INT;

    v_anchor_mmr        INT;
    v_anchor_range      INT;

    v_sel_queue_ids     INT[] := '{}';
    v_sel_player_ids    INT[] := '{}';
    v_sel_role_ids      INT[] := '{}';
    v_sel_mmrs          INT[] := '{}';
    v_sel_waits         INT[] := '{}';
    v_sel_teams         SMALLINT[] := '{}';

    v_role              RECORD;
    v_cand              RECORD;
    v_role_idx          INT := 0;
    v_got               INT;
    v_q1 INT; v_pl1 INT; v_m1 INT; v_w1 INT;
    v_q2 INT; v_pl2 INT; v_m2 INT; v_w2 INT;
    v_t1 SMALLINT; v_t2 SMALLINT;

    v_missing_roles     TEXT := '';
    v_found             INT := 0;
    v_total_mmr         INT := 0;
    v_avg_mmr           INT := 0;
    v_match_id          INT;
    v_champ_id          INT;
    i                   INT;
BEGIN
    PERFORM fn_expand_queue_ranges(p_mode_id, p_region_id);

    SELECT gm.map_id, gm.team_size, gm.uses_role_select
    INTO v_map_id, v_team_size, v_uses_role_select
    FROM game_modes gm
    WHERE gm.mode_id = p_mode_id;

    IF NOT FOUND THEN
        RETURN QUERY SELECT NULL::INT, 0, 0, 'Oyun modu bulunamadı.'::TEXT;
        RETURN;
    END IF;

    v_needed := v_team_size * 2;

    SELECT r.role_id INTO v_fill_role_id
    FROM roles r
    WHERE r.role_code = 'FILL';

    SELECT mq.entry_mmr, mq.current_mmr_range
    INTO v_anchor_mmr, v_anchor_range
    FROM matchmaking_queue mq
    WHERE mq.mode_id = p_mode_id
      AND mq.region_id = p_region_id
      AND mq.status = 'WAITING'
    ORDER BY mq.entered_at ASC
    LIMIT 1;

    IF NOT FOUND THEN
        RETURN QUERY SELECT NULL::INT, 0, 0, 'Kuyrukta bekleyen oyuncu bulunamadı.'::TEXT;
        RETURN;
    END IF;

    IF v_uses_role_select = TRUE THEN
        FOR v_role IN
            SELECT r.role_id, r.role_code
            FROM roles r
            WHERE r.role_code <> 'FILL'
            ORDER BY r.role_id
        LOOP
            v_role_idx := v_role_idx + 1;
            v_got := 0;

            FOR v_cand IN
                SELECT mq.queue_id, mq.player_id, mq.entry_mmr,
                       GREATEST(0, EXTRACT(EPOCH FROM (CURRENT_TIMESTAMP - mq.entered_at))::INT) AS wait_sec
                FROM matchmaking_queue mq
                WHERE mq.mode_id = p_mode_id
                  AND mq.region_id = p_region_id
                  AND mq.status = 'WAITING'
                  AND ABS(mq.entry_mmr - v_anchor_mmr) <= v_anchor_range
                  AND NOT (mq.queue_id = ANY(v_sel_queue_ids))
                  AND (
                        mq.primary_role_id = v_role.role_id
                     OR (mq.allow_secondary_role = TRUE AND mq.secondary_role_id = v_role.role_id)
                     OR mq.primary_role_id = v_fill_role_id
                     OR (mq.allow_secondary_role = TRUE AND mq.secondary_role_id = v_fill_role_id)
                  )
                ORDER BY
                    CASE
                        WHEN mq.primary_role_id = v_role.role_id THEN 1
                        WHEN mq.secondary_role_id = v_role.role_id THEN 2
                        ELSE 3
                    END,
                    mq.entered_at ASC
                LIMIT 2
            LOOP
                v_got := v_got + 1;
                IF v_got = 1 THEN
                    v_q1 := v_cand.queue_id; v_pl1 := v_cand.player_id;
                    v_m1 := v_cand.entry_mmr; v_w1 := v_cand.wait_sec;
                ELSE
                    v_q2 := v_cand.queue_id; v_pl2 := v_cand.player_id;
                    v_m2 := v_cand.entry_mmr; v_w2 := v_cand.wait_sec;
                END IF;
            END LOOP;

            IF v_got = 2 THEN
                IF (v_role_idx % 2 = 1 AND v_m1 >= v_m2) OR (v_role_idx % 2 = 0 AND v_m1 < v_m2) THEN
                    v_t1 := 1; v_t2 := 2;
                ELSE
                    v_t1 := 2; v_t2 := 1;
                END IF;

                v_sel_queue_ids  := array_append(v_sel_queue_ids, v_q1);
                v_sel_player_ids := array_append(v_sel_player_ids, v_pl1);
                v_sel_role_ids   := array_append(v_sel_role_ids, v_role.role_id);
                v_sel_mmrs       := array_append(v_sel_mmrs, v_m1);
                v_sel_waits      := array_append(v_sel_waits, v_w1);
                v_sel_teams      := array_append(v_sel_teams, v_t1);

                v_sel_queue_ids  := array_append(v_sel_queue_ids, v_q2);
                v_sel_player_ids := array_append(v_sel_player_ids, v_pl2);
                v_sel_role_ids   := array_append(v_sel_role_ids, v_role.role_id);
                v_sel_mmrs       := array_append(v_sel_mmrs, v_m2);
                v_sel_waits      := array_append(v_sel_waits, v_w2);
                v_sel_teams      := array_append(v_sel_teams, v_t2);
            ELSE
                IF v_got = 1 THEN
                    v_sel_queue_ids := array_append(v_sel_queue_ids, v_q1);
                END IF;
                v_missing_roles := v_missing_roles || v_role.role_code || ', ';
            END IF;
        END LOOP;

        v_found := COALESCE(array_length(v_sel_queue_ids, 1), 0);

        IF v_missing_roles <> '' OR v_found < v_needed THEN
            RETURN QUERY SELECT
                NULL::INT,
                v_found,
                0,
                ('Eşleşme kurulamadı. Eksik rol(ler): ' || RTRIM(v_missing_roles, ', ') ||
                 ' (' || v_found || '/' || v_needed || ' uygun oyuncu, aralık: ±' || v_anchor_range || ' MMR)')::TEXT;
            RETURN;
        END IF;

    ELSE
        FOR v_cand IN
            WITH eligible AS (
                SELECT mq.queue_id, mq.player_id, mq.primary_role_id, mq.entry_mmr,
                       GREATEST(0, EXTRACT(EPOCH FROM (CURRENT_TIMESTAMP - mq.entered_at))::INT) AS wait_sec
                FROM matchmaking_queue mq
                WHERE mq.mode_id = p_mode_id
                  AND mq.region_id = p_region_id
                  AND mq.status = 'WAITING'
                  AND ABS(mq.entry_mmr - v_anchor_mmr) <= v_anchor_range
                ORDER BY mq.entered_at ASC
                LIMIT v_needed
            )
            SELECT e.*,
                   CASE WHEN (ROW_NUMBER() OVER (ORDER BY e.entry_mmr DESC)) % 2 = 1 THEN 1 ELSE 2 END::SMALLINT AS assigned_team
            FROM eligible e
        LOOP
            v_sel_queue_ids  := array_append(v_sel_queue_ids, v_cand.queue_id);
            v_sel_player_ids := array_append(v_sel_player_ids, v_cand.player_id);
            v_sel_role_ids   := array_append(v_sel_role_ids, v_cand.primary_role_id);
            v_sel_mmrs       := array_append(v_sel_mmrs, v_cand.entry_mmr);
            v_sel_waits      := array_append(v_sel_waits, v_cand.wait_sec);
            v_sel_teams      := array_append(v_sel_teams, v_cand.assigned_team);
        END LOOP;

        v_found := COALESCE(array_length(v_sel_queue_ids, 1), 0);

        IF v_found < v_needed THEN
            RETURN QUERY SELECT
                NULL::INT,
                v_found,
                0,
                ('Yeterli oyuncu bulunamadı: ' || v_found || '/' || v_needed ||
                 ' uygun oyuncu (aralık: ±' || v_anchor_range || ' MMR)')::TEXT;
            RETURN;
        END IF;
    END IF;

    FOR i IN 1 .. v_found LOOP
        v_total_mmr := v_total_mmr + v_sel_mmrs[i];
    END LOOP;
    v_avg_mmr := ROUND(v_total_mmr::NUMERIC / v_found)::INT;

    INSERT INTO matches (mode_id, map_id, region_id, avg_mmr, status)
    VALUES (p_mode_id, v_map_id, p_region_id, v_avg_mmr, 'IN_PROGRESS')
    RETURNING match_id INTO v_match_id;

    FOR i IN 1 .. v_found LOOP
        SELECT c.champion_id INTO v_champ_id
        FROM champions c
        WHERE c.default_role_id = v_sel_role_ids[i] AND c.is_enabled = TRUE
        ORDER BY RANDOM()
        LIMIT 1;

        IF v_champ_id IS NULL THEN
            SELECT c.champion_id INTO v_champ_id
            FROM champions c
            WHERE c.is_enabled = TRUE
            ORDER BY RANDOM()
            LIMIT 1;
        END IF;

        INSERT INTO match_players (
            match_id, player_id, team_no, assigned_role_id,
            champion_id, pre_match_mmr, queue_wait_sec
        )
        VALUES (
            v_match_id, v_sel_player_ids[i], v_sel_teams[i], v_sel_role_ids[i],
            v_champ_id, v_sel_mmrs[i], v_sel_waits[i]
        );

        UPDATE matchmaking_queue mq
        SET status = 'MATCHED'
        WHERE mq.queue_id = v_sel_queue_ids[i];
    END LOOP;

    RETURN QUERY SELECT
        v_match_id,
        v_found,
        v_avg_mmr,
        ('Maç #' || v_match_id || ' başarıyla oluşturuldu (' || v_found || ' oyuncu, Ort. MMR: ' || v_avg_mmr || ').')::TEXT;
END;
$$;

CREATE OR REPLACE FUNCTION fn_complete_match(p_match_id INT, p_winning_team INT)
RETURNS TABLE (
    player_riot_id  VARCHAR,
    team_no         SMALLINT,
    old_mmr         INT,
    new_mmr         INT,
    new_rank        VARCHAR,
    lp_change       INT
)
LANGUAGE plpgsql
AS $$
DECLARE
    v_mode_id     INT;
    v_mode_type   VARCHAR(10);
    v_status      VARCHAR(15);
    v_base_lp     INT := 0;
    v_mmr_delta   INT;
    v_lp_delta    INT;
    v_updated_mmr INT;
    v_rank_name   VARCHAR;
    rec           RECORD;
BEGIN
    IF p_winning_team NOT IN (1, 2) THEN
        RAISE EXCEPTION 'Kazanan takım 1 (Blue) veya 2 (Red) olmalıdır.';
    END IF;

    SELECT m.mode_id, m.status INTO v_mode_id, v_status
    FROM matches m
    WHERE m.match_id = p_match_id;

    IF NOT FOUND THEN
        RAISE EXCEPTION 'Maç bulunamadı (match_id = %).', p_match_id;
    END IF;

    IF v_status = 'COMPLETED' THEN
        RAISE EXCEPTION 'Bu maç zaten tamamlanmış.';
    END IF;

    SELECT gm.mode_type INTO v_mode_type
    FROM game_modes gm
    WHERE gm.mode_id = v_mode_id;

    IF v_mode_type = 'RANKED' THEN
        SELECT COALESCE(rm.base_lp_gain, 25) INTO v_base_lp
        FROM ranked_modes rm
        WHERE rm.mode_id = v_mode_id;
    END IF;

    UPDATE matches m
    SET winning_team = p_winning_team::SMALLINT,
        status       = 'COMPLETED',
        ended_at     = CURRENT_TIMESTAMP
    WHERE m.match_id = p_match_id;

    FOR rec IN
        SELECT mp.player_id, mp.team_no, p.riot_id, p.mmr AS cur_mmr
        FROM match_players mp
        JOIN players p ON p.player_id = mp.player_id
        WHERE mp.match_id = p_match_id
        ORDER BY mp.team_no, p.riot_id
    LOOP
        IF rec.team_no = p_winning_team THEN
            v_mmr_delta := 25;
            v_lp_delta  := v_base_lp;
        ELSE
            v_mmr_delta := -20;
            v_lp_delta  := CASE WHEN v_base_lp > 0 THEN -(v_base_lp - 5) ELSE 0 END;
        END IF;

        UPDATE match_players mp
        SET mmr_change = v_mmr_delta,
            lp_change  = v_lp_delta
        WHERE mp.match_id = p_match_id
          AND mp.player_id = rec.player_id;

        UPDATE players p
        SET mmr         = GREATEST(0, p.mmr + v_mmr_delta),
            lp          = GREATEST(0, p.lp + v_lp_delta),
            total_games = p.total_games + 1,
            wins        = p.wins + CASE WHEN rec.team_no = p_winning_team THEN 1 ELSE 0 END,
            losses      = p.losses + CASE WHEN rec.team_no <> p_winning_team THEN 1 ELSE 0 END
        WHERE p.player_id = rec.player_id
        RETURNING p.mmr INTO v_updated_mmr;

        SELECT r.rank_name INTO v_rank_name
        FROM players p
        JOIN ranks r ON r.rank_id = p.rank_id
        WHERE p.player_id = rec.player_id;

        player_riot_id := rec.riot_id;
        team_no        := rec.team_no;
        old_mmr        := rec.cur_mmr;
        new_mmr        := v_updated_mmr;
        new_rank       := v_rank_name;
        lp_change      := v_lp_delta;
        RETURN NEXT;
    END LOOP;
END;
$$;

CREATE OR REPLACE FUNCTION fn_get_queue_status(p_mode_id INT, p_region_id INT)
RETURNS TABLE (
    role_code                 VARCHAR,
    waiting_players           BIGINT,
    avg_wait_sec              INT,
    avg_mmr                   INT,
    avg_mmr_range             INT,
    secondary_unlocked_count  BIGINT
)
LANGUAGE plpgsql
AS $$
BEGIN
    RETURN QUERY
    SELECT
        r.role_code,
        COUNT(mq.queue_id) AS waiting_players,
        COALESCE(ROUND(AVG(GREATEST(0, EXTRACT(EPOCH FROM (CURRENT_TIMESTAMP - mq.entered_at)))))::INT, 0) AS avg_wait_sec,
        COALESCE(ROUND(AVG(mq.entry_mmr))::INT, 0) AS avg_mmr,
        COALESCE(ROUND(AVG(mq.current_mmr_range))::INT, 0) AS avg_mmr_range,
        COUNT(mq.queue_id) FILTER (WHERE mq.allow_secondary_role = TRUE) AS secondary_unlocked_count
    FROM roles r
    LEFT JOIN matchmaking_queue mq
           ON mq.primary_role_id = r.role_id
          AND mq.mode_id = p_mode_id
          AND mq.region_id = p_region_id
          AND mq.status = 'WAITING'
    GROUP BY r.role_id, r.role_code
    ORDER BY r.role_id;
END;
$$;

INSERT INTO regions (region_code, region_name, server_host, max_ping_ms) VALUES
('TR1',  'Turkey',        'tr.lol.riotgames.com',  60),
('EUW1', 'Europe West',   'euw.lol.riotgames.com', 90),
('NA1',  'North America', 'na.lol.riotgames.com',  140),
('KR',   'Korea',         'kr.lol.riotgames.com',  180);

INSERT INTO ranks (rank_name, min_mmr, max_mmr, rank_order) VALUES
('Iron',     0,    799,  1),
('Bronze',   800,  1049, 2),
('Silver',   1050, 1299, 3),
('Gold',     1300, 1549, 4),
('Platinum', 1550, 1799, 5),
('Emerald',  1800, 2049, 6),
('Diamond',  2050, 2349, 7),
('Master',   2350, 4000, 8);

INSERT INTO roles (role_code, role_name) VALUES
('TOP',     'Top Lane'),
('JUNGLE',  'Jungle'),
('MID',     'Mid Lane'),
('ADC',     'Bot / ADC'),
('SUPPORT', 'Support'),
('FILL',    'Fill');

INSERT INTO maps (map_name, max_players, is_active) VALUES
('Summoner''s Rift', 10, TRUE),
('Howling Abyss',    10, TRUE),
('Arena',             2, TRUE);

INSERT INTO champions (champion_name, default_role_id, difficulty, is_enabled) VALUES
('Darius',   1, 1, TRUE),
('Aatrox',   1, 2, TRUE),
('Camille',  1, 3, TRUE),
('Lee Sin',  2, 3, TRUE),
('Viego',    2, 2, TRUE),
('Vi',       2, 1, TRUE),
('Ahri',     3, 2, TRUE),
('Yasuo',    3, 3, TRUE),
('Orianna',  3, 2, TRUE),
('Jinx',     4, 2, TRUE),
('Kai''Sa',  4, 2, TRUE),
('Ezreal',   4, 2, TRUE),
('Thresh',   5, 3, TRUE),
('Lulu',     5, 1, TRUE),
('Nautilus', 5, 1, TRUE);

INSERT INTO game_modes (mode_name, map_id, team_size, mode_type, base_mmr_range, expand_per_sec, max_mmr_range, uses_role_select) VALUES
('Ranked Solo/Duo', 1, 5, 'RANKED', 100, 3.00, 500, TRUE),
('Ranked Flex',     1, 5, 'RANKED', 120, 3.50, 600, TRUE),
('Normal Draft',    1, 5, 'CASUAL', 150, 4.00, 700, TRUE),
('ARAM',            2, 5, 'CASUAL', 200, 5.00, 800, FALSE),
('1v1 Showdown',    3, 1, 'CASUAL', 100, 4.00, 600, FALSE);

INSERT INTO ranked_modes (mode_id, min_account_level, max_party_size, max_rank_tier_diff, base_lp_gain, decay_days) VALUES
(1, 30, 2, 1, 25, 28),
(2, 30, 5, 2, 22, 28);

INSERT INTO casual_modes (mode_id, allow_mirror_match, is_random_champion, allow_bot_fill, max_party_size) VALUES
(3, FALSE, FALSE, FALSE, 5),
(4, TRUE,  TRUE,  FALSE, 5),
(5, TRUE,  FALSE, FALSE, 1);

INSERT INTO players (riot_id, email, region_id, account_level, mmr, rank_id, lp, primary_role_id, secondary_role_id, total_games, wins, losses) VALUES
('Kaan#TR1',   'kaan@mail.com',   1, 85,  1350, 4, 40, 1, 3, 42, 23, 19),
('Mert#TR1',   'mert@mail.com',   1, 110, 1420, 4, 65, 1, 2, 58, 31, 27),
('Ege#TR1',    'ege@mail.com',    1, 74,  1380, 4, 50, 2, 1, 36, 19, 17),
('Burak#TR1',  'burak@mail.com',  1, 92,  1510, 4, 80, 3, 2, 64, 36, 28),
('Selin#TR1',  'selin@mail.com',  1, 67,  1340, 4, 35, 3, 5, 29, 15, 14),
('Emre#TR1',   'emre@mail.com',   1, 120, 1390, 4, 55, 3, 4, 71, 37, 34),
('Zeynep#TR1', 'zeynep@mail.com', 1, 53,  1310, 4, 20, 4, 5, 24, 13, 11),
('Can#TR1',    'can@mail.com',    1, 105, 1460, 4, 70, 4, 3, 60, 33, 27),
('Deniz#TR1',  'deniz@mail.com',  1, 88,  1360, 4, 45, 5, 3, 48, 25, 23),
('Yusuf#TR1',  'yusuf@mail.com',  1, 45,  1280, 3, 85, 6, 5, 33, 17, 16),
('Arda#TR1',   'arda@mail.com',   1, 95,  1540, 4, 90, 3, 1, 52, 29, 23),
('Elif#TR1',   'elif@mail.com',   1, 130, 1560, 5, 15, 4, 3, 77, 42, 35),
('Kerem#TR1',  'kerem@mail.com',  1, 15,  950,  2, 10, 1, 3, 8,  4,  4),
('Ozan#TR1',   'ozan@mail.com',   1, 62,  1400, 4, 50, 2, 3, 40, 20, 20),
('Caps#EUW1',  'caps@mail.com',   2, 210, 2450, 8, 120, 3, 1, 150, 92, 58),
('Faker#KR',   'faker@mail.com',  4, 350, 2650, 8, 280, 3, 5, 210, 138, 72);

INSERT INTO parties (leader_player_id, mode_id, status) VALUES
(1, 1, 'IN_QUEUE');

INSERT INTO party_members (party_id, player_id, is_ready) VALUES
(1, 1, TRUE),
(1, 2, TRUE);

INSERT INTO queue_penalties (player_id, penalty_type, reason, lp_deduction, expires_at, is_active) VALUES
(14, 'DODGE_LOCKOUT', 'Champion select dodge', 5, CURRENT_TIMESTAMP + INTERVAL '2 hours', TRUE);

INSERT INTO matchmaking_queue (player_id, party_id, mode_id, region_id, primary_role_id, secondary_role_id, entry_mmr, entered_at) VALUES
(1,  1,    1, 1, 1, 3, 0, CURRENT_TIMESTAMP - INTERVAL '90 seconds'),
(2,  1,    1, 1, 1, 2, 0, CURRENT_TIMESTAMP - INTERVAL '60 seconds'),
(3,  NULL, 1, 1, 2, 1, 0, CURRENT_TIMESTAMP - INTERVAL '50 seconds'),
(4,  NULL, 1, 1, 3, 2, 0, CURRENT_TIMESTAMP - INTERVAL '70 seconds'),
(5,  NULL, 1, 1, 3, 5, 0, CURRENT_TIMESTAMP - INTERVAL '40 seconds'),
(6,  NULL, 1, 1, 3, 4, 0, CURRENT_TIMESTAMP - INTERVAL '35 seconds'),
(7,  NULL, 1, 1, 4, 5, 0, CURRENT_TIMESTAMP - INTERVAL '55 seconds'),
(8,  NULL, 1, 1, 4, 3, 0, CURRENT_TIMESTAMP - INTERVAL '30 seconds'),
(9,  NULL, 1, 1, 5, 3, 0, CURRENT_TIMESTAMP - INTERVAL '48 seconds'),
(10, NULL, 1, 1, 6, 5, 0, CURRENT_TIMESTAMP - INTERVAL '65 seconds'),
(11, NULL, 5, 1, 3, 1, 0, CURRENT_TIMESTAMP - INTERVAL '40 seconds'),
(12, NULL, 5, 1, 4, 3, 0, CURRENT_TIMESTAMP - INTERVAL '25 seconds');

INSERT INTO matches (mode_id, map_id, region_id, avg_mmr, winning_team, status, started_at, ended_at) VALUES
(5, 3, 2, 2550, 1, 'COMPLETED', CURRENT_TIMESTAMP - INTERVAL '2 hours', CURRENT_TIMESTAMP - INTERVAL '1 hour 50 minutes');

INSERT INTO match_players (match_id, player_id, team_no, assigned_role_id, champion_id, pre_match_mmr, mmr_change, lp_change, kills, deaths, assists, queue_wait_sec) VALUES
(1, 15, 1, 3, 7, 2425, 25,  0, 5, 2, 0, 32),
(1, 16, 2, 3, 8, 2670, -20, 0, 2, 5, 0, 28);

INSERT INTO mmr_history (player_id, match_id, old_mmr, new_mmr, old_rank_id, new_rank_id) VALUES
(15, 1, 2425, 2450, 8, 8),
(16, 1, 2670, 2650, 8, 8);
