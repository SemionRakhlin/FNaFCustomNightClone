#pragma once
#include <iostream>
#include <string>
#include "sqlite3.h"

class Database {
private:
	sqlite3* db = nullptr;

	bool execSql(const char* sql) {
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
			if (errMsg) {
				std::cerr << "SQL Error: " << errMsg << std::endl;
				sqlite3_free(errMsg);
			}
			return false;
		}
		return true;
	}

public:
	Database() {
		if (sqlite3_open("game.db", &db) != SQLITE_OK) {
			std::cerr << "can't open database: " << sqlite3_errmsg(db) << std::endl;
			db = nullptr;
			return;
		}

		execSql(
			"CREATE TABLE IF NOT EXISTS Players ("
			"Username TEXT PRIMARY KEY, "
			"Score INTEGER NOT NULL DEFAULT 0);");
		char* errMsg = nullptr;
		sqlite3_exec(db, "ALTER TABLE Players ADD COLUMN Score INTEGER DEFAULT 0;",
			nullptr, nullptr, &errMsg);
		if (errMsg) {
			std::string err = errMsg;
			sqlite3_free(errMsg);
			if (err.find("duplicate column") == std::string::npos) {
				std::cerr << "SQL migration note: " << err << std::endl;
			}
		}
	}

	~Database() {
		if (db) {
			sqlite3_close(db);
		}
	}

	bool isOpen() const { return db != nullptr; }

	void registerPlayer(const std::string& username) {
		if (!db) {
			std::cerr << "Database is not open." << std::endl;
			return;
		}

		const char* insertSQL =
			"INSERT OR IGNORE INTO Players (Username, Score) VALUES (?, 0);";
		sqlite3_stmt* stmt = nullptr;

		if (sqlite3_prepare_v2(db, insertSQL, -1, &stmt, nullptr) != SQLITE_OK) {
			std::cerr << "Prepare failed (register): " << sqlite3_errmsg(db) << std::endl;
			return;
		}

		sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
		if (sqlite3_step(stmt) != SQLITE_DONE) {
			std::cerr << "Register failed: " << sqlite3_errmsg(db) << std::endl;
		}
		sqlite3_finalize(stmt);
	}

	void saveScore(const std::string& username, int score) {
		if (!db) {
			std::cerr << "Database is not open." << std::endl;
			return;
		}

		const char* upsertSQL =
			"INSERT INTO Players (Username, Score) VALUES (?, ?) "
			"ON CONFLICT(Username) DO UPDATE SET "
			"Score = MAX(Score, excluded.Score);";
		sqlite3_stmt* stmt = nullptr;

		if (sqlite3_prepare_v2(db, upsertSQL, -1, &stmt, nullptr) != SQLITE_OK) {
			std::cerr << "Prepare failed (save score): " << sqlite3_errmsg(db) << std::endl;
			return;
		}

		sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_int(stmt, 2, score);
		if (sqlite3_step(stmt) != SQLITE_DONE) {
			std::cerr << "Save score failed: " << sqlite3_errmsg(db) << std::endl;
		}
		sqlite3_finalize(stmt);
	}
};
