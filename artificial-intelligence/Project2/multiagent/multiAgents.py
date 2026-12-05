# multiAgents.py
# --------------
# Licensing Information:  You are free to use or extend these projects for
# educational purposes provided that (1) you do not distribute or publish
# solutions, (2) you retain this notice, and (3) you provide clear
# attribution to UC Berkeley, including a link to http://ai.berkeley.edu.
# 
# Attribution Information: The Pacman AI projects were developed at UC Berkeley.
# The core projects and autograders were primarily created by John DeNero
# (denero@cs.berkeley.edu) and Dan Klein (klein@cs.berkeley.edu).
# Student side autograding was added by Brad Miller, Nick Hay, and
# Pieter Abbeel (pabbeel@cs.berkeley.edu).


from util import manhattanDistance
from game import Directions
import random, util

from game import Agent
from pacman import GameState

class ReflexAgent(Agent):
    """
    A reflex agent chooses an action at each choice point by examining
    its alternatives via a state evaluation function.

    The code below is provided as a guide.  You are welcome to change
    it in any way you see fit, so long as you don't touch our method
    headers.
    """


    def getAction(self, gameState: GameState):
        """
        You do not need to change this method, but you're welcome to.

        getAction chooses among the best options according to the evaluation function.

        Just like in the previous project, getAction takes a GameState and returns
        some Directions.X for some X in the set {NORTH, SOUTH, WEST, EAST, STOP}
        """
        # Collect legal moves and successor states
        legalMoves = gameState.getLegalActions()

        # Choose one of the best actions
        scores = [self.evaluationFunction(gameState, action) for action in legalMoves]
        bestScore = max(scores)
        bestIndices = [index for index in range(len(scores)) if scores[index] == bestScore]
        chosenIndex = random.choice(bestIndices) # Pick randomly among the best

        "Add more of your code here if you want to"

        return legalMoves[chosenIndex]

    def evaluationFunction(self, currentGameState: GameState, action):
        """
        Design a better evaluation function here.

        The evaluation function takes in the current and proposed successor
        GameStates (pacman.py) and returns a number, where higher numbers are better.

        The code below extracts some useful information from the state, like the
        remaining food (newFood) and Pacman position after moving (newPos).
        newScaredTimes holds the number of moves that each ghost will remain
        scared because of Pacman having eaten a power pellet.

        Print out these variables to see what you're getting, then combine them
        to create a masterful evaluation function.
        """
        # Useful information you can extract from a GameState (pacman.py)
        successorGameState = currentGameState.generatePacmanSuccessor(action)
        newPos = successorGameState.getPacmanPosition()
        newFood = successorGameState.getFood()
        newGhostStates = successorGameState.getGhostStates()
        newScaredTimes = [ghostState.scaredTimer for ghostState in newGhostStates]

        "*** YOUR CODE HERE ***"
        s = successorGameState.getScore()
        if newFood.asList():
            m = float('inf')
            for food in newFood.asList():
                m = min(m, manhattanDistance(newPos, food))
            s += (1 / m)
        for scared in newScaredTimes:
            if scared == 0:
                s -= 1
        return s

def scoreEvaluationFunction(currentGameState: GameState):
    """
    This default evaluation function just returns the score of the state.
    The score is the same one displayed in the Pacman GUI.

    This evaluation function is meant for use with adversarial search agents
    (not reflex agents).
    """
    return currentGameState.getScore()

class MultiAgentSearchAgent(Agent):
    """
    This class provides some common elements to all of your
    multi-agent searchers.  Any methods defined here will be available
    to the MinimaxPacmanAgent, AlphaBetaPacmanAgent & ExpectimaxPacmanAgent.

    You *do not* need to make any changes here, but you can if you want to
    add functionality to all your adversarial search agents.  Please do not
    remove anything, however.

    Note: this is an abstract class: one that should not be instantiated.  It's
    only partially specified, and designed to be extended.  Agent (game.py)
    is another abstract class.
    """

    def __init__(self, evalFn = 'scoreEvaluationFunction', depth = '2'):
        self.index = 0 # Pacman is always agent index 0
        self.evaluationFunction = util.lookup(evalFn, globals())
        self.depth = int(depth)

class MinimaxAgent(MultiAgentSearchAgent):
    """
    Your minimax agent (question 2)
    """

    def getAction(self, gameState: GameState):
        """
        Returns the minimax action from the current gameState using self.depth
        and self.evaluationFunction.

        Here are some method calls that might be useful when implementing minimax.

        gameState.getLegalActions(agentIndex):
        Returns a list of legal actions for an agent
        agentIndex=0 means Pacman, ghosts are >= 1

        gameState.generateSuccessor(agentIndex, action):
        Returns the successor game state after an agent takes an action

        gameState.getNumAgents():
        Returns the total number of agents in the game

        gameState.isWin():
        Returns whether or not the game state is a winning state

        gameState.isLose():
        Returns whether or not the game state is a losing state
        """
        "*** YOUR CODE HERE ***"
        def value(state, depth, agentIndex):
            if state.isWin() or state.isLose() or (depth == 0):
                return self.evaluationFunction(state)
            if agentIndex == 0:
                return max_value(state, depth, agentIndex)
            else:
                return min_value(state, depth, agentIndex)

        def max_value(state, depth, agentIndex):
            m = float('-inf')
            actions = state.getLegalActions(agentIndex)
            if not actions:
                return self.evaluationFunction(state)
            for a in actions:
                s = state.generateSuccessor(agentIndex, a)
                m = max(m, value(s, depth, agentIndex + 1))
            return m

        def min_value(state, depth, agentIndex):
            m = float('inf')
            actions = state.getLegalActions(agentIndex)
            if not actions:
                return self.evaluationFunction(state)

            numAgents = state.getNumAgents()
            if agentIndex == numAgents - 1:
                nAgent = 0
                nDepth = depth - 1
            else:
                nAgent = agentIndex + 1
                nDepth = depth

            for a in actions:
                s = state.generateSuccessor(agentIndex, a)
                m = min(m, value(s, nDepth, nAgent))
            return m

        lActions = gameState.getLegalActions(0)
        if not lActions:
            return None

        best_a = lActions[0]
        best_s = float ('-inf')
        for action in lActions:
            successor = gameState.generateSuccessor(0, action)
            s = value(successor, self.depth, 1)
            if s > best_s:
                best_s = s
                best_a = action
        return best_a

class AlphaBetaAgent(MultiAgentSearchAgent):
    """
    Your minimax agent with alpha-beta pruning (question 3)
    """

    def getAction(self, gameState: GameState):
        """
        Returns the minimax action using self.depth and self.evaluationFunction
        """
        "*** YOUR CODE HERE ***"
        def value(state, depth, agentIndex, alpha, beta):
            if state.isWin() or state.isLose() or depth == 0:
                return self.evaluationFunction(state)
            if agentIndex == 0:
                return max_value(state, depth, agentIndex, alpha, beta)
            else:
                return min_value(state, depth, agentIndex, alpha, beta)

        def max_value(state, depth, agentIndex, alpha, beta):
            m = float('-inf')
            actions = state.getLegalActions(agentIndex)
            if not actions:
                return self.evaluationFunction(state)
            for a in actions:
                s = state.generateSuccessor(agentIndex, a)
                m = max(m, value(s, depth, agentIndex + 1, alpha, beta))
                if m > beta:
                    return m
                alpha = max(alpha, m)
            return m

        def min_value(state, depth, agentIndex, alpha, beta):
            m = float('inf')
            actions = state.getLegalActions(agentIndex)
            if not actions:
                return self.evaluationFunction(state)

            numAgents = state.getNumAgents()
            if agentIndex == numAgents - 1:
                nAgent = 0
                nDepth = depth - 1
            else:
                nAgent = agentIndex + 1
                nDepth = depth

            for a in actions:
                s = state.generateSuccessor(agentIndex, a)
                m = min(m, value(s, nDepth, nAgent, alpha, beta))
                if m < alpha:
                    return m
                beta = min(beta, m)
            return m

        lActions = gameState.getLegalActions(0)
        if not lActions:
            return None

        best_a = lActions[0]
        best_s = float ('-inf')
        alpha = float('-inf')
        beta = float('inf')
        for action in lActions:
            successor = gameState.generateSuccessor(0, action)
            s = value(successor, self.depth, 1, alpha, beta)
            if s > best_s:
                best_s = s
                best_a = action
            alpha = max(alpha, best_s)
        return best_a

class ExpectimaxAgent(MultiAgentSearchAgent):
    """
      Your expectimax agent (question 4)
    """

    def getAction(self, gameState: GameState):
        """
        Returns the expectimax action using self.depth and self.evaluationFunction

        All ghosts should be modeled as choosing uniformly at random from their
        legal moves.
        """
        "*** YOUR CODE HERE ***"
        def value(state, depth, agentIndex):
            if state.isWin() or state.isLose() or depth == 0:
                return self.evaluationFunction(state)
            if agentIndex == 0:
                return max_value(state, depth, agentIndex)
            else:
                return exp_value(state, depth, agentIndex)

        def max_value(state, depth, agentIndex):
            m = float('-inf')
            actions = state.getLegalActions(agentIndex)
            if not actions:
                return self.evaluationFunction(state)
            for a in actions:
                s = state.generateSuccessor(agentIndex, a)
                m = max(m, value(s, depth, agentIndex + 1))
            return m

        def exp_value(state, depth, agentIndex):
            e = 0
            actions = state.getLegalActions(agentIndex)
            if not actions:
                return self.evaluationFunction(state)

            numAgents = state.getNumAgents()
            if agentIndex == numAgents - 1:
                nAgent = 0
                nDepth = depth - 1
            else:
                nAgent = agentIndex + 1
                nDepth = depth

            prob = (1 / len(actions))
            e = 0
            for a in actions:
                s = state.generateSuccessor(agentIndex, a)
                e += prob * value(s, nDepth, nAgent)
            return e

        lActions = gameState.getLegalActions(0)
        if not lActions:
            return None

        best_a = lActions[0]
        best_s = float ('-inf')
        for action in lActions:
            successor = gameState.generateSuccessor(0, action)
            s = value(successor, self.depth, 1)
            if s > best_s:
                best_s = s
                best_a = action
        return best_a

def betterEvaluationFunction(currentGameState: GameState):
    """
    Your extreme ghost-hunting, pellet-nabbing, food-gobbling, unstoppable
    evaluation function (question 5).

    DESCRIPTION: <write something here so we know what you did>
        A ideia aqui eh basicamente ter mais pesos para que o pacman
    foque nas comidas e principalmente na capsula mais perto focando
    em comer o fantasma assustado que aumenta a pontuacao e penalizando
    pela proximidade do fantasma ao pacman
    """
    "*** YOUR CODE HERE ***"
    """
    successorGameState = currentGameState.generatePacmanSuccessor(action)
    newPos = successorGameState.getPacmanPosition()
    newFood = successorGameState.getFood()
    newGhostStates = successorGameState.getGhostStates()
    newScaredTimes = [ghostState.scaredTimer for ghostState in newGhostStates]

    s = successorGameState.getScore()
    if newFood.asList():
        m = float('inf')
        for food in newFood.asList():
            m = min(m, manhattanDistance(newPos, food))
        s += (1 / m)
    for scared in newScaredTimes:
        if scared == 0:
            s -= 1
    return s
    """
    s = currentGameState.getScore()
    pacmanPos = currentGameState.getPacmanPosition()
    foodList = currentGameState.getFood().asList()
    capsules = currentGameState.getCapsules()
    ghostStates = currentGameState.getGhostStates()

    if currentGameState.isWin():
        return float('inf')
    if currentGameState.isLose():
        return float('-inf')

    if foodList:
        minFoodDist = float('inf')
        for f in foodList:
            dist = manhattanDistance(pacmanPos, f)
            if dist < minFoodDist:
                minFoodDist = dist
        # consumir uma comida compensa a perda de até 10 passos
        # penaliza bastante pela comida faltante
        s += (10 / minFoodDist)
        s -= (5 * len(foodList))

    # diminuir capsula compensa os desvios (prioridade para comer o fantasma)
    s -= (50 * len(capsules))
    if capsules:
        minCapDist = float('inf')
        for cap in capsules:
            dist = manhattanDistance(pacmanPos, cap)
            if dist < minCapDist:
                minCapDist = dist
        # vale 25 o consumo da capsula
        s += (25 / minCapDist)

    for ghost in ghostStates:
        ghostPos = ghost.getPosition()
        dist = manhattanDistance(pacmanPos, ghostPos)
        scaredTimer = ghost.scaredTimer
        # perseguicao do fantasma (maior prioridade)
        if scaredTimer > 0:
            s += (100 / (dist + 1))
        else:
            # penaliza por fantasma perto
            if dist <= 1:
                s -= 500
            elif dist <= 2:
                s -= 250
    return s
# Abbreviation
better = betterEvaluationFunction
