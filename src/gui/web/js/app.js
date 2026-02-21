// ZeroAI Web界面主逻辑
class ZeroAIApp {
    constructor() {
        this.currentModel = null;
        this.models = [];
        this.currentStep = 1;
        this.totalSteps = 4;
        this.messageHistory = [];
        
        this.initElements();
        this.initEventListeners();
        this.initCEFBridge();
        this.loadLocalModels();
    }

    initElements() {
        // DOM元素引用
        this.modelItems = document.getElementById('modelItems');
        this.modelCount = document.getElementById('modelCount');
        this.currentModelEl = document.getElementById('currentModel');
        this.modelStatus = document.getElementById('modelStatus');
        this.messagesContainer = document.getElementById('messagesContainer');
        this.messageInput = document.getElementById('messageInput');
        this.sendBtn = document.getElementById('sendBtn');
        this.loadModelBtn = document.getElementById('loadModelBtn');
        this.downloadModelBtn = document.getElementById('downloadModelBtn');
        this.nextStepBtn = document.getElementById('nextStepBtn');
        this.prevStepBtn = document.getElementById('prevStepBtn');
        this.finishSetupBtn = document.getElementById('finishSetupBtn');
        this.temperatureInput = document.getElementById('temperature');
        this.tempValue = document.getElementById('tempValue');
        this.downloadModal = document.getElementById('downloadModal');
        this.closeModalBtn = document.getElementById('closeModalBtn');
        
        // 步骤元素
        this.steps = document.querySelectorAll('.step');
    }

    initEventListeners() {
        // 模型管理
        this.loadModelBtn.addEventListener('click', () => this.onLoadModel());
        this.downloadModelBtn.addEventListener('click', () => this.openDownloadModal());
        
        // 聊天功能
        this.sendBtn.addEventListener('click', () => this.sendMessage());
        this.messageInput.addEventListener('keydown', (e) => {
            if (e.key === 'Enter' && !e.shiftKey) {
                e.preventDefault();
                this.sendMessage();
            }
        });
        
        // 自动调整文本框高度
        this.messageInput.addEventListener('input', () => {
            this.messageInput.style.height = 'auto';
            this.messageInput.style.height = Math.min(this.messageInput.scrollHeight, 120) + 'px';
        });

        // 设置向导
        this.nextStepBtn.addEventListener('click', () => this.nextStep());
        this.prevStepBtn.addEventListener('click', () => this.prevStep());
        this.finishSetupBtn.addEventListener('click', () => this.finishSetup());
        
        // 温度滑块
        this.temperatureInput.addEventListener('input', (e) => {
            this.tempValue.textContent = e.target.value;
        });

        // 模态框
        this.closeModalBtn.addEventListener('click', () => this.closeDownloadModal());
        
        // 其他按钮
        document.getElementById('clearChatBtn').addEventListener('click', () => this.clearChat());
        document.getElementById('browsePathBtn').addEventListener('click', () => this.browsePath());
    }

    initCEFBridge() {
        // C++ Bridge通信
        window.cefQuery = window.cefQuery || function(options) {
            console.log('CEF Query:', options.request);
            // 模拟响应
            setTimeout(() => {
                if (options.onSuccess) {
                    options.onSuccess(JSON.stringify({ status: 'success' }));
                }
            }, 100);
        };
    }

    async loadLocalModels() {
        // 模拟加载本地模型
        this.models = [
            { name: 'Llama-2-7b-chat', size: '3.8GB', quant: 'Q4_K_M', active: false },
            { name: 'Mistral-7B-Instruct', size: '4.1GB', quant: 'Q4_K_M', active: false },
            { name: 'Qwen-7B-Chat', size: '4.0GB', quant: 'Q4_K_M', active: false }
        ];
        
        this.updateModelList();
    }

    updateModelList() {
        if (this.models.length === 0) {
            this.modelItems.innerHTML = `
                <div class="model-item empty">
                    <p>暂无本地模型</p>
                    <small>点击下载模型开始</small>
                </div>
            `;
            this.modelCount.textContent = '0';
            return;
        }

        let html = '';
        this.models.forEach((model, index) => {
            html += `
                <div class="model-item ${model.active ? 'active' : ''}" data-index="${index}">
                    <div class="model-name">${model.name}</div>
                    <div style="display: flex; justify-content: space-between; margin-top: 8px;">
                        <span style="font-size: 12px; color: var(--text-secondary);">${model.size}</span>
                        <span style="font-size: 12px; color: var(--accent-color);">${model.quant}</span>
                    </div>
                </div>
            `;
        });

        this.modelItems.innerHTML = html;
        this.modelCount.textContent = this.models.length;

        // 添加点击事件
        document.querySelectorAll('.model-item').forEach(item => {
            item.addEventListener('click', () => this.selectModel(item.dataset.index));
        });
    }

    selectModel(index) {
        this.models.forEach(m => m.active = false);
        this.models[index].active = true;
        this.currentModel = this.models[index];
        this.updateModelList();
        
        // 更新界面状态
        this.currentModelEl.textContent = this.currentModel.name;
        this.currentModelEl.style.color = 'var(--text-primary)';
        this.modelStatus.innerHTML = `✅ 已加载: ${this.currentModel.name}`;
        this.modelStatus.style.color = 'var(--success-color)';
        
        // 移除欢迎消息，添加系统消息
        if (this.messagesContainer.children.length === 1) {
            this.addSystemMessage(`模型 "${this.currentModel.name}" 加载成功，可以开始对话了！`);
        }
    }

    onLoadModel() {
        if (!this.currentModel) {
            this.addSystemMessage('请先选择一个模型', 'warning');
            return;
        }
        
        // 调用C++加载模型
        window.cefQuery({
            request: JSON.stringify({
                action: 'loadModel',
                model: this.currentModel.name
            }),
            onSuccess: (response) => {
                this.addSystemMessage(`模型 "${this.currentModel.name}" 加载成功！`);
            },
            onFailure: (err) => {
                this.addSystemMessage(`模型加载失败: ${err}`, 'error');
            }
        });
    }

    async sendMessage() {
        const message = this.messageInput.value.trim();
        if (!message) return;
        
        if (!this.currentModel) {
            this.addSystemMessage('请先加载模型', 'warning');
            return;
        }

        // 添加用户消息
        this.addUserMessage(message);
        this.messageInput.value = '';
        this.messageInput.style.height = 'auto';

        // 模拟AI响应
        this.addAIMessage('正在思考...', true);
        
        // 调用C++推理
        window.cefQuery({
            request: JSON.stringify({
                action: 'generate',
                prompt: message,
                temperature: parseFloat(this.temperatureInput.value),
                contextLength: parseInt(document.getElementById('contextLength').value)
            }),
            onSuccess: (response) => {
                const data = JSON.parse(response);
                this.updateLastAIMessage(data.response);
            },
            onFailure: (err) => {
                this.updateLastAIMessage('生成失败: ' + err);
            }
        });
    }

    addUserMessage(content) {
        const messageDiv = document.createElement('div');
        messageDiv.className = 'message user';
        messageDiv.innerHTML = `
            <div class="message-avatar">👤</div>
            <div class="message-content">
                <div>${this.escapeHtml(content)}</div>
                <div class="message-time">${this.getCurrentTime()}</div>
            </div>
        `;
        
        this.messagesContainer.appendChild(messageDiv);
        this.scrollToBottom();
    }

    addAIMessage(content, isStreaming = false) {
        const messageDiv = document.createElement('div');
        messageDiv.className = 'message ai';
        messageDiv.innerHTML = `
            <div class="message-avatar">🤖</div>
            <div class="message-content">
                <div class="ai-response">${this.escapeHtml(content)}</div>
                <div class="message-time">${this.getCurrentTime()}</div>
            </div>
        `;
        
        this.messagesContainer.appendChild(messageDiv);
        this.scrollToBottom();
    }

    updateLastAIMessage(content) {
        const lastMessage = this.messagesContainer.lastElementChild;
        if (lastMessage && lastMessage.classList.contains('ai')) {
            const responseDiv = lastMessage.querySelector('.ai-response');
            responseDiv.innerHTML = this.escapeHtml(content);
        }
    }

    addSystemMessage(content, type = 'info') {
        // 移除欢迎消息如果有
        if (this.messagesContainer.children.length === 1) {
            this.messagesContainer.innerHTML = '';
        }

        const messageDiv = document.createElement('div');
        messageDiv.className = 'message system';
        messageDiv.innerHTML = `
            <div class="message-content" style="background-color: var(--bg-tertiary);">
                <div>${type === 'error' ? '❌ ' : type === 'warning' ? '⚠️ ' : 'ℹ️ '}${this.escapeHtml(content)}</div>
                <div class="message-time">${this.getCurrentTime()}</div>
            </div>
        `;
        
        this.messagesContainer.appendChild(messageDiv);
        this.scrollToBottom();
    }

    clearChat() {
        this.messagesContainer.innerHTML = `
            <div class="welcome-message">
                <div class="welcome-icon">🤖</div>
                <h3>欢迎使用 ZeroAI</h3>
                <p>选择或加载一个本地模型开始对话</p>
                <div class="tips">
                    <span class="tip">💡 支持GGUF格式模型</span>
                    <span class="tip">⚡ 纯本地推理，无需联网</span>
                    <span class="tip">🖥️ GPU/CPU 自动加速</span>
                </div>
            </div>
        `;
    }

    nextStep() {
        if (this.currentStep < this.totalSteps) {
            this.steps.forEach(step => step.classList.remove('active'));
            this.currentStep++;
            document.querySelector(`.step[data-step="${this.currentStep}"]`).classList.add('active');
            this.updateWizardUI();
        }
    }

    prevStep() {
        if (this.currentStep > 1) {
            this.steps.forEach(step => step.classList.remove('active'));
            this.currentStep--;
            document.querySelector(`.step[data-step="${this.currentStep}"]`).classList.add('active');
            this.updateWizardUI();
        }
    }

    updateWizardUI() {
        document.querySelector('.step-indicator').textContent = `步骤 ${this.currentStep}/${this.totalSteps}`;
        this.prevStepBtn.disabled = this.currentStep === 1;
        this.nextStepBtn.style.display = this.currentStep === this.totalSteps ? 'none' : 'block';
    }

    finishSetup() {
        // 保存设置
        const config = {
            modelPath: document.getElementById('modelPath').value,
            gpuAccel: document.getElementById('gpuAccel').checked,
            threadCount: document.getElementById('threadCount').value,
            contextLength: document.getElementById('contextLength').value,
            temperature: this.temperatureInput.value
        };
        
        // 调用C++保存配置
        window.cefQuery({
            request: JSON.stringify({
                action: 'saveConfig',
                config: config
            })
        });
        
        this.addSystemMessage('配置已保存！');
    }

    openDownloadModal() {
        this.downloadModal.style.display = 'block';
        // 加载模型列表
        this.loadModelGallery();
    }

    closeDownloadModal() {
        this.downloadModal.style.display = 'none';
    }

    loadModelGallery() {
        const gallery = this.downloadModal.querySelector('.model-gallery');
        if (gallery) {
            gallery.innerHTML = `
                <div style="display: grid; grid-template-columns: repeat(2, 1fr); gap: 16px;">
                    <div class="model-item" style="cursor: default;">
                        <h4>Llama-2-7B-Chat</h4>
                        <p style="color: var(--text-secondary);">Meta 开源模型，适合通用对话</p>
                        <div style="margin-top: 12px;">
                            <span style="font-size: 12px;">3.8GB (Q4_K_M)</span>
                            <button style="float: right;" onclick="window.app.downloadModel('llama-2-7b')">下载</button>
                        </div>
                    </div>
                    <div class="model-item" style="cursor: default;">
                        <h4>Mistral-7B-Instruct</h4>
                        <p style="color: var(--text-secondary);">Mistral AI 模型，性能优异</p>
                        <div style="margin-top: 12px;">
                            <span style="font-size: 12px;">4.1GB (Q4_K_M)</span>
                            <button style="float: right;" onclick="window.app.downloadModel('mistral-7b')">下载</button>
                        </div>
                    </div>
                </div>
            `;
        }
    }

    downloadModel(modelId) {
        window.cefQuery({
            request: JSON.stringify({
                action: 'downloadModel',
                modelId: modelId
            }),
            onSuccess: () => {
                alert('下载任务已开始');
                this.closeDownloadModal();
            }
        });
    }

    browsePath() {
        window.cefQuery({
            request: JSON.stringify({
                action: 'browseFolder'
            }),
            onSuccess: (path) => {
                document.getElementById('modelPath').value = path;
            }
        });
    }

    escapeHtml(text) {
        const div = document.createElement('div');
        div.textContent = text;
        return div.innerHTML;
    }

    getCurrentTime() {
        const now = new Date();
        return `${now.getHours().toString().padStart(2, '0')}:${now.getMinutes().toString().padStart(2, '0')}`;
    }

    scrollToBottom() {
        this.messagesContainer.scrollTop = this.messagesContainer.scrollHeight;
    }
}

// 初始化应用
document.addEventListener('DOMContentLoaded', () => {
    window.app = new ZeroAIApp();
});