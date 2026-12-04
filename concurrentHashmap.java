import java.util.concurrent.atomic.AtomicReferenceArray;

public class Hashmap {
    public static class Node {
    final int key;
    final int value;
    final int next;

    Node(int key, int value, Node next) {
        this.key = key;
        this.value = value;
        this.next = next;
    }
}

    private final AtomicReferenceArray<Node> buckets;
    private final int capacity;

    public Hashmap(int capacity) {
        if (capacity <= 0) {
            throw new IllegalArgumentException("Capacity must be positive");
        }

        this.capacity = capacity;
        this.buckets = new AtomicReferenceArray<>(capacity);
    }

    private int hash(int key) {
        return Math.floorMod(key, capacity);
    }

    public void put(int key, int value) {
        int index = hash(key);

        while(true) {
            Node oldhead = buckets.get(index);

            List<Node> nodes = new ArrayList<>();
            boolean found = false;

            Node current = head;

            while(current != null) {
                if(current.key == key) {
                    nodes.add(new Node(key, value, null));
                    found = true;
                } else {
                    nodes.add(
                        new Node(current.key, current.value, null)
                    );
                }

                current = current.next;
            }

            if (!found) {
                nodes.add(0, new Node(key, value, null));
            }

            Node newHead = null;

            for (int i = nodes.size() - 1; i >= 0; i--) {
                Node node = nodes.get(i);
                newHead = new Node(
                    node.key,
                    node.value,
                    newHead
                );
            }

            if (buckets.compareAndSet(index, oldHead, newHead)) {
                return;
            }
        }
    }

    public void increment(int key) {
        int index = hash(key);

        while (true) {
            Node oldHead = buckets.get(index);

            List<Node> nodes = new ArrayList<>();
            boolean found = false;

            Node current = oldHead;

            while (current != null) {
                if (current.key == key) {
                    nodes.add(
                        new Node(key, current.value + 1, null)
                    );
                    found = true;
                } else {
                    nodes.add(
                        new Node(current.key, current.value, null)
                    );
                }

                current = current.next;
            }

            if (!found) {
                nodes.add(0, new Node(key, 1, null));
            }

            Node newHead = null;

            for (int i = nodes.size() - 1; i >= 0; i--) {
                Node node = nodes.get(i);
                newHead = new Node(
                    node.key,
                    node.value,
                    newHead
                );
            }

            if (buckets.compareAndSet(index, oldHead, newHead)) {
                return;
            }
        }
    }

    public Integer get(int key) {
        int index = hash(key);

        Node current = buckets.get(index);

        while (current != null) {
            if (current.key == key) {
                return current.value;
            }

            current = current.next;
        }

        return null;
    }

    public void remove(int key) {
        int index = hash(key);

        while (true) {
            Node oldHead = buckets.get(index);

            List<Node> nodes = new ArrayList<>();
            boolean found = false;

            Node current = oldHead;

            while (current != null) {
                if (current.key == key) {
                    found = true;
                } else {
                    nodes.add(
                        new Node(current.key, current.value, null)
                    );
                }

                current = current.next;
            }

            if (!found) {
                return;
            }

            Node newHead = null;

            for (int i = nodes.size() - 1; i >= 0; i--) {
                Node node = nodes.get(i);
                newHead = new Node(
                    node.key,
                    node.value,
                    newHead
                );
            }

            if (buckets.compareAndSet(index, oldHead, newHead)) {
                return;
            }
        }
    }
}
