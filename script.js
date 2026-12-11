/*
 * Rock Paper Scissors - Lovable Prototype
 * Main JavaScript file
 * Based on ChatGPT discussion about converting Lovable prototypes
 */

// Game state
const GAME_STATE = {
    playerScore: 0,
    computerScore: 0,
    draws: 0,
    gamesPlayed: 0,
    history: [],
    MAX_HISTORY: 10
};

// DOM elements
const elements = {
    choices: document.querySelectorAll('.choice-btn'),
    resultMessage: document.getElementById('result-message'),
    resultScreen: document.querySelector('.result'),
    playerScore: document.getElementById('player-score'),
    computerScore: document.getElementById('computer-score'),
    drawsScore: document.getElementById('draws'),
    historyList: document.getElementById('history-list'),
    menuBtn: document.getElementById('menu-btn'),
    statusText: document.querySelector('.status-text')
};

// Initialize game
function initGame() {
    // Reset scores
    GAME_STATE.playerScore = 0;
    GAME_STATE.computerScore = 0;
    GAME_STATE.draws = 0;
    GAME_STATE.gamesPlayed = 0;
    GAME_STATE.history = [];

    updateDisplay();
    
    // Add event listeners
    elements.choices.forEach(btn => {
        btn.addEventListener('click', () => handleChoiceClick(btn.dataset.choice));
    });

    elements.menuBtn.addEventListener('click', resetGame);
    
    // Update status
    elements.statusText.textContent = 'Make your choice';
}

// Handle choice click
function handleChoiceClick(choice) {
    // Computer choice
    const choices = ['rock', 'paper', 'scissors'];
    const computerChoice = choices[Math.floor(Math.random() * 3)];
    
    // Determine winner
    const result = determineWinner(choice, computerChoice);
    
    // Update state
    updateState(choice, computerChoice, result);
    
    // Display result
    displayResult(choice, computerChoice, result);
    
    // Add to history
    addToHistory(choice, computerChoice, result);
}

// Determine winner
function determineWinner(player, computer) {
    // Win conditions: rock beats scissors, scissors beats paper, paper beats rock
    const winConditions = {
        rock: 'scissors',
        scissors: 'paper',
        paper: 'rock'
    };
    
    if (player === computer) {
        return 'draw';
    }
    
    if (winConditions[player] === computer) {
        return 'player';
    }
    
    return 'computer';
}

// Update game state
function updateState(player, computer, result) {
    GAME_STATE.gamesPlayed++;
    
    switch (result) {
        case 'player':
            GAME_STATE.playerScore++;
            break;
        case 'computer':
            GAME_STATE.computerScore++;
            break;
        case 'draw':
            GAME_STATE.draws++;
            break;
    }
    
    // Add to history (prepend, limit max)
    GAME_STATE.history.unshift({
        player,
        computer,
        result,
        time: new Date().toLocaleTimeString()
    });
    
    if (GAME_STATE.history.length > GAME_STATE.MAX_HISTORY) {
        GAME_STATE.history.pop();
    }
}

// Display result UI
function displayResult(player, computer, result) {
    const choiceNames = {
        rock: 'Rock',
        paper: 'Paper',
        scissors: 'Scissors'
    };
    
    const resultClasses = {
        draw: 'draw',
        player: 'player',
        computer: 'computer'
    };
    
    const resultTexts = {
        draw: `It's a Draw! Both chose ${choiceNames[player]}`,
        player: `You Win! ${choiceNames[player]} beats ${choiceNames[computer]}`,
        computer: `You Lose! ${choiceNames[computer]} beats ${choiceNames[player]}`
    };
    
    const resultColors = {
        draw: '#f5a623',
        player: '#2ecc71',
        computer: '#e74c3c'
    };
    
    // Update result message
    elements.resultMessage.textContent = resultTexts[result];
    elements.resultMessage.style.color = resultColors[result];
    
    // Show result screen
    elements.resultScreen.style.opacity = '0';
    elements.resultScreen.style.display = 'block';
    
    // Force reflow for animation
    void elements.resultScreen.offsetWidth;
    
    elements.resultScreen.style.opacity = '1';
    
    // Hide after 2.5 seconds
    setTimeout(() => {
        elements.resultScreen.style.opacity = '0';
        setTimeout(() => {
            elements.resultScreen.style.display = 'none';
        }, 500);
    }, 2500);
}

// Update display
function updateDisplay() {
    elements.playerScore.textContent = GAME_STATE.playerScore;
    elements.computerScore.textContent = GAME_STATE.computerScore;
    elements.drawsScore.textContent = GAME_STATE.draws;
    
    // Update status
    elements.statusText.textContent = 'Make your choice';
    
    // Render history
    renderHistory();
}

// Render history
function renderHistory() {
    if (GAME_STATE.history.length === 0) {
        elements.historyList.innerHTML = '<div style="color: var(--muted); padding: 10px;">No games played yet</div>';
        return;
    }
    
    elements.historyList.innerHTML = GAME_STATE.history.map(entry => {
        const outcome = entry.result === 'draw' ? 'Draw' : 
                        entry.result === 'player' ? 'Win' : 'Loss';
        const color = entry.result === 'draw' ? '#f5a623' :
                      entry.result === 'player' ? '#2ecc71' : '#e74c3c';
        
        return `<div style="color: var(--text); padding: 8px 12px; margin: 4px 0; border-radius: 6px; background: rgba(255,255,255,0.05);">
            ${entry.time} - You: ${entry.player} vs Computer: ${entry.computer} - <span style="color: ${color}; font-weight: bold;">${outcome}</span>
        </div>`;
    }).join('');
}

// Reset game
function resetGame() {
    initGame();
}

// Initialize on load
document.addEventListener('DOMContentLoaded', initGame);

// Export for testing (if needed)
if (typeof module !== 'undefined' && module.exports) {
    module.exports = { initGame, handleChoiceClick };
}