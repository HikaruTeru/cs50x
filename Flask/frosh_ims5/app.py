from cs50 import SQL
from flask import Flask, redirect, render_template, request

app = Flask(__name__)

db = SQL("sqlite:///froshims.db")

SPORTS = [
    "Basketball",
    "Soccer",
    "Ultimate Frisbee"
]

# 首页 GET /：把运动列表传给模板渲染表单，用户在这里填名字、选运动
@app.route("/")
def index():
    return render_template("index.html", sports=SPORTS)

# 注销：收到要删除的 id，从数据库删掉这条记录，跳回名单页
@app.route("/deregister", methods=["POST"])
def deregister():
    id = request.form.get("id")     # Forget registrant
    if id:
        db.execute("DELETE FROM registrants WHERE id = ?", id)
    return redirect("/registrants")

# 注册：POST /register，收到表单后如果合法，就把数据存进数据库
@app.route("/register", methods=["POST"])
def register():
    name = request.form.get("name")     
    sport = request.form.get("sport")
    if not name or sport not in SPORTS:   # 验证 name/sport 是否为空/合法
        return render_template("failure.html")

    db.execute("INSERT INTO registrants (name, sport) VALUES(?, ?)", name, sport)

    return redirect("/registrants")   # 重定向到 /registrants

# 名单页：查看名单，从数据库读出所有人并显示
@app.route("/registrants")
def registrants():
    registrants = db.execute("SELECT * FROM registrants")
    return render_template("registrants.html", registrants=registrants)

