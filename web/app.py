from flask import Flask, render_template, jsonify, request
import sqlite3
import os
import re
import socket

app = Flask(__name__)

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DB_PATH = os.path.join(BASE_DIR, "database", "dormitory.db")

# ESP8266 硬件控制地址
ESP8266_IP = "10.139.200.202"
ESP8266_PORT = 8890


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


# 网页 LED 控制接口
@app.route("/api/light", methods=["POST"])
def control_light():
    data = request.get_json(silent=True) or {}
    action = data.get("action")

    commands = {
        "on": "LIGHT_ON\n",
        "off": "LIGHT_OFF\n"
    }

    if action not in commands:
        return jsonify({
            "success": False,
            "message": "无效的操作，请使用 on 或 off"
        }), 400

    try:
        with socket.create_connection(
            (ESP8266_IP, ESP8266_PORT), timeout=5
        ) as client:
            client.settimeout(5)
            client.sendall(commands[action].encode("utf-8"))
            response = client.recv(1024).decode(
                "utf-8", errors="replace"
            ).strip()

        expected = "OK:LIGHT_ON" if action == "on" else "OK:LIGHT_OFF"

        if response != expected:
            return jsonify({
                "success": False,
                "message": "ESP8266 未确认执行",
                "device_response": response
            }), 502

        return jsonify({
            "success": True,
            "action": action,
            "message": "开灯成功" if action == "on" else "关灯成功",
            "device_response": response
        })

    except (socket.timeout, OSError) as error:
        return jsonify({
            "success": False,
            "message": "无法连接 ESP8266：" + str(error)
        }), 502



# 网页风扇控制接口
@app.route("/api/fan", methods=["POST"])
def control_fan():
    data = request.get_json(silent=True) or {}
    action = data.get("action")

    commands = {
        "on": "FAN_ON\n",
        "off": "FAN_OFF\n"
    }

    if action not in commands:
        return jsonify({
            "success": False,
            "message": "无效的操作，请使用 on 或 off"
        }), 400

    try:
        with socket.create_connection(
            (ESP8266_IP, ESP8266_PORT), timeout=5
        ) as client:
            client.settimeout(5)
            client.sendall(commands[action].encode("utf-8"))
            response = client.recv(1024).decode(
                "utf-8", errors="replace"
            ).strip()

        expected = "OK:FAN_ON" if action == "on" else "OK:FAN_OFF"

        if response != expected:
            return jsonify({
                "success": False,
                "message": "ESP8266 未确认执行",
                "device_response": response
            }), 502

        return jsonify({
            "success": True,
            "action": action,
            "message": "开启风扇成功" if action == "on" else "关闭风扇成功",
            "device_response": response
        })

    except (socket.timeout, OSError) as error:
        return jsonify({
            "success": False,
            "message": "无法连接 ESP8266：" + str(error)
        }), 502


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=False)
