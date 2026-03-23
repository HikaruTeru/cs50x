
from flask import Flask,render_template,request

app = Flask(__name__)

@app.route("/")   
def index():
    return render_template("index.html", name=request.args.get("name", "world"))


# app.py - 传递变量到模板
name = request.args.get("name", "World")  # 读取 URL 参数，默认值为 "World"
return render_template("index.html", name=name)
                                     # ^ 模板中的占位符名  ^ Python 变量



