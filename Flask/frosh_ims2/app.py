
from flask import Flask,render_template,request

app = Flask(__name__)

REGISTRANTS = {} 
SPORTS = [
    "Basketball", 
    "Soccer", 
    "Ultimate Frisbee"
]

@app.route("/")   
def index():
    return render_template("index.html",sports=SPORTS)

@app.route("/register", methods=["POST"])
def register():
    name = request.form.get("student_name")      # 获取 name 字段
    sport = request.form.get("sport")    # 获取 sport 字段
    
    if not name:                # 名字为空，拒绝
        return render_template("failure.html")
    if sport not in SPORTS:     # 运动不在合法列表里，拒绝
        return render_template("failure.html")

    REGISTRANTS[name] = sport            # 写入全局字典
    return render_template("success.html")

@app.route("/registrants")
def registrants():
    return render_template("registrants.html",registrants = REGISTRANTS)
