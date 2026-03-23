
# 导入 Flask 默认的 session 代理对象（此时还是个空代理）
from flask import Flask, redirect, render_template, request, session
# 导入 flask_session 扩展的 Session类，作用是替换 Flask 默认的 session 实现
from flask_session import Session

# Configure app
app = Flask(__name__)

# Configure session 配置 Session 存储方式为服务器端文件系统
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

@app.route("/")
def index():
    # 安全读取 session 中的 name 键，键不存在时返回 None 而不抛出异常
    if not session.get("name"):
        return redirect("/login")    # 302 跳转到 /login，实现访问控制
    return render_template("index.html")    # 已登录则渲染 index.html


# 同一路由处理两种 HTTP 方法：GET 返回登录表单页，POST 处理表单提交
@app.route("/login", methods=["GET", "POST"])
def login():
    if request.method == "POST":
        # 从 POST 请求体中读取 name 字段，若字段缺失返回 None
        session["name"] = request.form.get("name")  # ← 值从表单来，写入字典
        return redirect("/")    # 写入 session 后执行 PRG 模式，redirect 到 /
    return render_template("login.html")


@app.route("/logout")
def logout():
    session["name"] = None
    return redirect("/")
