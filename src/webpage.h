#ifndef WEBPAGE_H
#define WEBPAGE_H

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Local Text Chat with IP</title>
    <style>
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: #1e1e1e; color: #fff; margin: 0; padding: 20px; display: flex; flex-direction: column; height: 90vh; }
        h2 { text-align: center; margin-bottom: 5px; color: #00adb5; }
        #status { text-align: center; color: #55ff55; font-size: 14px; margin-bottom: 15px; }
        
        /* حقل الاسم */
        #profileArea { max-width: 500px; margin: 0 auto 15px auto; display: flex; gap: 10px; width: 100%; }
        #usernameInput { flex: 1; padding: 10px; border: none; border-radius: 5px; background: #3d3d3d; color: #fff; font-size: 14px; }
        
        #chatBox { flex: 1; background: #2d2d2d; border-radius: 8px; padding: 15px; overflow-y: auto; box-shadow: inset 0 0 10px rgba(0,0,0,0.5); display: flex; flex-direction: column; gap: 10px; }
        .msg { padding: 10px 14px; border-radius: 15px; max-width: 70%; word-wrap: break-word; font-size: 15px; }
        .msg.me { background: #00adb5; align-self: flex-end; color: #fff; }
        .msg.other { background: #3a3b3c; align-self: flex-start; color: #fff; }
        
        #inputArea { display: flex; gap: 10px; margin-top: 15px; }
        #msgInput { flex: 1; padding: 12px; border: none; border-radius: 5px; background: #3d3d3d; color: #fff; font-size: 16px; }
        #msgInput:focus { outline: 2px solid #00adb5; }
        #sendBtn { padding: 0 25px; background: #00adb5; color: white; border: none; border-radius: 5px; font-size: 16px; cursor: pointer; font-weight: bold; }
        #sendBtn:hover { background: #008c95; }
    </style>
</head>
<body>

    <h2>ESP32 Local Chatroom</h2>
    <div id="status">Connecting to ESP32 Server...</div>

    <div id="profileArea">
        <input type="text" id="usernameInput" placeholder="Enter your name..." autocomplete="off">
    </div>

    <div id="chatBox"></div>

    <div id="inputArea">
        <input type="text" id="msgInput" placeholder="Type a message..." disabled autocomplete="off">
        <button id="sendBtn" disabled>Send</button>
    </div>

    <script>
        const ws = new WebSocket(`ws://${window.location.hostname}/ws`);
        const statusDiv = document.getElementById('status');
        const chatBox = document.getElementById('chatBox');
        const msgInput = document.getElementById('msgInput');
        const usernameInput = document.getElementById('usernameInput');
        const sendBtn = document.getElementById('sendBtn');

        // استعادة الاسم المحفوظ سابقاً في هذا المتصفح
        if(localStorage.getItem('chatUsername')) {
            usernameInput.value = localStorage.getItem('chatUsername');
        }

        usernameInput.addEventListener('input', () => {
            localStorage.setItem('chatUsername', usernameInput.value.trim());
        });

        function loadChatHistory() {
            const history = JSON.parse(localStorage.getItem('textChatHistoryIP')) || [];
            chatBox.innerHTML = '';
            history.forEach(data => appendMessage(data.text, data.type));
            scrollToBottom();
        }

        function saveMessageToHistory(text, type) {
            const history = JSON.parse(localStorage.getItem('textChatHistoryIP')) || [];
            history.push({ text, type });
            localStorage.setItem('textChatHistoryIP', JSON.stringify(history));
        }

        function appendMessage(text, type) {
            const msgDiv = document.createElement('div');
            msgDiv.classList.add('msg', type);
            msgDiv.innerText = text;
            chatBox.appendChild(msgDiv);
        }

        function scrollToBottom() {
            chatBox.scrollTop = chatBox.scrollHeight;
        }

        ws.onopen = () => {
            statusDiv.innerText = "Connected to Local Network Chat!";
            msgInput.disabled = false;
            sendBtn.disabled = false;
            loadChatHistory();
        };

        ws.onclose = () => {
            statusDiv.innerText = "Disconnected from ESP32.";
            msgInput.disabled = true;
            sendBtn.disabled = true;
        };

        // استقبال الرسائل (التي تحتوي الآن على الاسم والـ IP المضافين من الـ ESP32)
        ws.onmessage = (event) => {
            appendMessage(event.data, 'other');
            saveMessageToHistory(event.data, 'other');
            scrollToBottom();
        };

        function sendMessage() {
            const message = msgInput.value.trim();
            let username = usernameInput.value.trim();
            if (message === '') return;
            if (username === '') username = "Anonymous";

            // نرسل الاسم والنص مفصولين برمز خاص ليفهمهم الـ ESP32 (مثال: Name|||Message)
            const payload = username + "|||" + message;
            ws.send(payload);

            // عرضها محلياً للمستخدم الحالي مع كلمة "You"
            const localDisplay = `[You]: ${message}`;
            appendMessage(localDisplay, 'me');
            saveMessageToHistory(localDisplay, 'me');
            
            msgInput.value = '';
            scrollToBottom();
        }

        sendBtn.addEventListener('click', sendMessage);
        msgInput.addEventListener('keypress', (e) => {
            if (e.key === 'Enter') sendMessage();
        });
    </script>
</body>
</html>
)rawliteral";

#endif