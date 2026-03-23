document.addEventListener('DOMContentLoaded',function(){
    // 在 DOM 树中选取第一个 <form> 标签，并为其注册一个 submit 事件监听器
    document.querySelector('form').addEventListener('submit',function(event){
        // 声明变量name，通过 ID选择器 (#name) 获取输入框当前的文本内容 (.value)
        let name = document.querySelector('#name').value;

        // 调用浏览器内置函数 alert，弹出显示拼接后的欢迎信息
        alert('hello,' + name);
        
        // 阻止表单的默认提交行为（默认会刷新页面或跳转 URL）
        // 这样用户就能停留在当前页面看到 alert
        event.preventDefault();
    });
});