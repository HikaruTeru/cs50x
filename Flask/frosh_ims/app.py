from flask import Flask,render_template,request

app = Flask(__name__)

# app.py 顶部声明全局字典
REGISTRANTS = {}  # key: 学生姓名, value: 运动项目

@app.route("/")   
def index():
    return render_template("index.html")

@app.route("/register", methods=["POST"])
def register():
    name = request.form.get("student_name")      # 获取 name 字段
    sport = request.form.get("sport")    # 获取 sport 字段
    REGISTRANTS[name] = sport            # 写入全局字典
    return render_template("success.html")

@app.route("/registrants")
def registrants():
    return render_template("registrants.html",registrants = REGISTRANTS)
    # 参数格式：模板占位符名=Python变量值

