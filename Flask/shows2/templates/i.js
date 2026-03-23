

// 监听输入框，用户每按一个键就触发
let input = document.querySelector('input');
input.addEventListener('input', async function() {
    
    // 向服务器发请求，拿回JSON数据
    let response = await fetch('/search?q=' + input.value);
    let shows = await response.json();
    
    let html = '';  // 先准备一个空字符串，用来拼接HTML
    
    for (let id in shows)   // 循环遍历每条结果，id 是索引（0、1、2...）
    {      
        // shows[id].title 取出每条记录的标题
        // .replace(...) 是安全处理，防止标题里含有特殊字符破坏页面结构
        let title = shows[id].title.replace('<', '&lt;').replace('&', '&amp;');

        html += '<li>' + title + '</li>';   // 每次循环往字符串里追加一个 <li>
    }

    // 把拼好的HTML塞进页面的 <ul> 里
    document.querySelector('ul').innerHTML = html;
});


