from PIL import Image
import face_recognition

# 将图片加载为一个 NumPy 数组
# 因为 face_recognition 库底层是基于C++的dlib库，处理的是矩阵数据
image = face_recognition.load_image_file("office.jpg")

# 定位人脸： face_locations 是核心函数
# 返回一个列表，里面包含了图中发现的所有人脸坐标
face_locations = face_recognition.face_locations(image)
for face_location in face_locations:
    # 坐标格式：(top, right, bottom, left) 代表的是人脸框的四个边界
    top, right, bottom, left = face_location

    # NumPy 切片操作：直接在原图数组上按照坐标截取人脸部分
    face_image = image[top:bottom, left:right]
    
    # ace_recognition 处理的是数组，而显示图片常用 Pillow
    # 将“数字矩阵”转回“图片对象” 
    pil_image = Image.fromarray(face_image)
    pil_image.show()