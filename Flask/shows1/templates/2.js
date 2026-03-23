

let input = document.querySelector('input');  // 找到页面上的input输入框

// 监听用户每次按键，只要输入有变化就触发
input.addEventListener('input', async function() {

    // 发请求给服务器，比如 /search?q=office
    let response = await fetch('/search?q=' + input.value);

    // 拿回服务器返回的HTML片段（就是那几个<li>）
    let shows = await response.text();

    // 把<li>们塞进页面的<ul>里
    document.querySelector('ul').innerHTML = shows;
});

