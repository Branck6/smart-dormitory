from flask import Flask, render_template, jsonify, request
import sqlite3
import os
import re

app = Flask(__name__)

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DB_PATH = os.path.join(BASE_DIR, "database", "dormitory.db")


def get_db():
    conn = sqlite3.connect(DB_PATH)
    conn.row_factory = sqlite3.Row
    return conn


@app.route("/")
def index():
    return render_template("index.html")


@app.route("/api/latest")
def latest():
    conn = get_db()
    row = conn.execute(
        "SELECT id, room, temperature, humidity, created_at "
        "FROM environment ORDER BY id DESC LIMIT 1"
    ).fetchone()
    conn.close()

    if row is None:
        return jsonify({"error": "暂无监测数据"}), 404

    return jsonify(dict(row))


@app.route("/api/history")
def history():
    date = request.args.get("date")

    conn = get_db()

    if date:
        if not re.fullmatch(r"\d{4}-\d{2}-\d{2}", date):
            conn.close()
            return jsonify({"error": "日期格式错误，请使用 YYYY-MM-DD"}), 400

        rows = conn.execute(
            "SELECT id, room, temperature, humidity, created_at "
            "FROM environment WHERE date(created_at) = ? "
            "ORDER BY id DESC",
            (date,)
        ).fetchall()
    else:
        rows = conn.execute(
            "SELECT id, room, temperature, humidity, created_at "
            "FROM environment ORDER BY id DESC LIMIT 50"
        ).fetchall()

    conn.close()
    return jsonify([dict(row) for row in rows])


@app.route("/api/statistics")
def statistics():
    date = request.args.get("date")

    if not date or not re.fullmatch(r"\d{4}-\d{2}-\d{2}", date):
        return jsonify({"error": "请提供正确日期，格式为 YYYY-MM-DD"}), 400

    conn = get_db()
    row = conn.execute(
        """
        SELECT
            COUNT(*) AS count,
            ROUND(MAX(temperature), 1) AS max_temperature,
            ROUND(MIN(temperature), 1) AS min_temperature,
            ROUND(AVG(temperature), 1) AS avg_temperature,
            ROUND(MAX(humidity), 1) AS max_humidity,
            ROUND(MIN(humidity), 1) AS min_humidity,
            ROUND(AVG(humidity), 1) AS avg_humidity
        FROM environment
        WHERE date(created_at) = ?
        """,
        (date,)
    ).fetchone()
    conn.close()

    return jsonify(dict(row))


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=False)
