"""
Disciplina: EDPAA 2026/2 — T2 Parte 1
Aluno: Icaro Duarte Gavazza Lima — Matrícula: 2026230168
"""

class MaxHeap:

    def __init__(self):
        self._heap = []      # list[tuple[float, item]] — (prioridade, item)
        self._pos = {}       # dict[item, int]          — item -> índice
        self._size = 0

    def push(self, priority, item):
        if item in self._pos:
            idx = self._pos[item]
            if priority > self._heap[idx][0]:
                self._heap[idx] = (priority, item)
                self._sift_up(idx)
            return

        self._heap.append((priority, item))
        self._pos[item] = self._size
        self._size += 1
        self._sift_up(self._size - 1)

    def pop_max(self):

        if self.is_empty():
            raise IndexError("pop_max em heap vazio")

        top = self._heap[0]
        last_idx = self._size - 1

        # Move o último elemento para a raiz e remove o último slot.
        self._swap(0, last_idx)
        self._heap.pop()
        del self._pos[top[1]]
        self._size -= 1

        if self._size > 0:
            self._sift_down(0)

        return top

    def is_empty(self):
        return self._size == 0

    def __len__(self):
        return self._size

    def _swap(self, i, j):
        if i == j:
            return
        self._heap[i], self._heap[j] = self._heap[j], self._heap[i]
        self._pos[self._heap[i][1]] = i
        self._pos[self._heap[j][1]] = j

    def _sift_up(self, i):
        # Pai deve ser >= filho. Sobe enquanto filho > pai.
        while i > 0:
            parent = (i - 1) // 2
            if self._heap[i][0] <= self._heap[parent][0]:
                break
            self._swap(i, parent)
            i = parent

    def _sift_down(self, i):
        # Desce enquanto algum filho > atual.
        n = self._size
        while True:
            left = 2 * i + 1
            right = 2 * i + 2
            largest = i

            if left < n and self._heap[left][0] > self._heap[largest][0]:
                largest = left
            if right < n and self._heap[right][0] > self._heap[largest][0]:
                largest = right

            if largest == i:
                break
            self._swap(i, largest)
            i = largest


    def __str__(self):
        return self._heap.__str__()