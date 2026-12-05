# search.py
# ---------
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


"""
In search.py, you will implement generic search algorithms which are called by
Pacman agents (in searchAgents.py).
"""

import util

class SearchProblem:
    """
    This class outlines the structure of a search problem, but doesn't implement
    any of the methods (in object-oriented terminology: an abstract class).

    You do not need to change anything in this class, ever.
    """

    def getStartState(self):
        """
        Returns the start state for the search problem.
        """
        util.raiseNotDefined()

    def isGoalState(self, state):
        """
          state: Search state

        Returns True if and only if the state is a valid goal state.
        """
        util.raiseNotDefined()

    def getSuccessors(self, state):
        """
          state: Search state

        For a given state, this should return a list of triples, (successor,
        action, stepCost), where 'successor' is a successor to the current
        state, 'action' is the action required to get there, and 'stepCost' is
        the incremental cost of expanding to that successor.
        """
        util.raiseNotDefined()

    def getCostOfActions(self, actions):
        """
         actions: A list of actions to take

        This method returns the total cost of a particular sequence of actions.
        The sequence must be composed of legal moves.
        """
        util.raiseNotDefined()


def tinyMazeSearch(problem):
    """
    Returns a sequence of moves that solves tinyMaze.  For any other maze, the
    sequence of moves will be incorrect, so only use this for tinyMaze.
    """
    from game import Directions
    s = Directions.SOUTH
    w = Directions.WEST
    return  [s, s, w, s, w, w, s, w]

def depthFirstSearch(problem: SearchProblem):
    """
    Search the deepest nodes in the search tree first.

    Your search algorithm needs to return a list of actions that reaches the
    goal. Make sure to implement a graph search algorithm.

    To get started, you might want to try some of these simple commands to
    understand the search problem that is being passed in:

    print("Start:", problem.getStartState())
    print("Is the start a goal?", problem.isGoalState(problem.getStartState()))
    print("Start's successors:", problem.getSuccessors(problem.getStartState()))

    Start: A
    Is the start a goal? False
    Start's successors: [('B', '0:A->B', 1.0), ('C', '1:A->C', 2.0), ('D', '2:A->D', 4.0)]
    """
    "*** YOUR CODE HERE ***"
    
    # inicializa a pilha
    stack = util.Stack()
    # pega o primeiro elemento (posicao inicial)
    start = problem.getStartState()
    stack.push((start, [], 0)) # (state, path, cost)
    # inicializa um conjunto de posicoes visitados
    visited = set()

    while not stack.isEmpty():
        # tira o elemento da pilha
        state, path, cost = stack.pop()
        if state not in visited:
            visited.add(state)
            # verifica se eh o estado final
            if problem.isGoalState(state):
                return path
            # adiciona os proxs estados
            for successor in problem.getSuccessors(state):
                nextState, action, stepCost = successor
                # poda a arvore para o nodo ja visitado
                if nextState not in visited:
                    totalPath = path + [action]
                    totalCost = cost + stepCost
                    stack.push((nextState, totalPath, totalCost))
    return []

def breadthFirstSearch(problem: SearchProblem):
    """Search the shallowest nodes in the search tree first."""
    "*** YOUR CODE HERE ***"
    # inicializa a fila (troca a pilha para fila)
    queue = util.Queue()
    start = problem.getStartState()
    queue.push((start, [], 0))
    visited = set()
    while not queue.isEmpty():
        state, path, cost = queue.pop()
        if state not in visited:
            visited.add(state)
            if problem.isGoalState(state):
                return path
            for successor in problem.getSuccessors(state):
                nextState, action, stepCost = successor
                if nextState not in visited:
                    totalPath = path + [action]
                    totalCost = cost + stepCost
                    queue.push((nextState, totalPath, totalCost))
    return []

def uniformCostSearch(problem: SearchProblem):
    """Search the node of least total cost first."""
    "*** YOUR CODE HERE ***"
    # inicizaliza a fila de prioridades
    priority_queue = util.PriorityQueue()
    start = problem.getStartState()
    priority_queue.push((start, [], 0), 0)
    # usar dicionario em vez de set pois precisa guardar os custos
    visited = {}
    while not priority_queue.isEmpty():
        state, path, cost = priority_queue.pop()
        # verifica tambem sobre o custo, se custo maior ou igual ignora (poda a arvore)
        if state not in visited or cost < visited[state]:
            # guarda o custo
            visited[state] = cost
            if problem.isGoalState(state):
                return path
            for successor in problem.getSuccessors(state):
                nextState, action, stepCost = successor
                # aqui também verifica o custo do proximo estado, se menor entao considera o caminho
                # caso maior ignora (poda a arvore)
                totalPath = path + [action]
                totalCost = cost + stepCost
                if nextState not in visited or totalCost < visited[nextState]:
                    priority_queue.push((nextState, totalPath, totalCost), totalCost)
    return []

def nullHeuristic(state, problem=None):
    """
    A heuristic function estimates the cost from the current state to the nearest
    goal in the provided SearchProblem.  This heuristic is trivial.
    """
    return 0

def aStarSearch(problem: SearchProblem, heuristic=nullHeuristic):
    """Search the node that has the lowest combined cost and heuristic first."""
    "*** YOUR CODE HERE ***"
    priority_queue = util.PriorityQueue()
    start = problem.getStartState()
    g = 0
    h = heuristic(start, problem)
    priority_queue.push((start, [], g), g + h)
    visited = {}
    while not priority_queue.isEmpty():
        state, path, cost = priority_queue.pop()
        if state not in visited or cost < visited[state]:
            visited[state] = cost
            if problem.isGoalState(state):
                return path
            for successor in problem.getSuccessors(state):
                nextState, action, stepCost = successor
                g = cost + stepCost
                if nextState not in visited or g < visited[nextState]:
                    totalPath = path + [action]
                    h = heuristic(nextState, problem)
                    f = g + h
                    priority_queue.push((nextState, totalPath, g), f)
    return []

# Abbreviations
bfs = breadthFirstSearch
dfs = depthFirstSearch
astar = aStarSearch
ucs = uniformCostSearch
