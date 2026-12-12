
# C++ Banking System Using Doubly Linked Lists — Full Pseudocode (Parts A–G)

## Data structures used
Only two linked-list structures store records:
- Account DLL: `head` and `tail` point to `AccountNode` records.
- Transaction DLL: `head` and `tail` point to `TransactionNode` records.
No arrays, vectors, stacks, queues, hash tables, or trees are used to store account or transaction records.

Money is stored as integer minor units (for example, cents) to avoid floating-point money calculations.

---

## Part A — DLL foundation and node creation

### Account node
```text
STRUCT AccountNode
    accountNumber
    customerName
    passwordForDemo
    balanceInMinorUnits
    active
    prev
    next
END STRUCT
```

### Transaction node
```text
STRUCT TransactionNode
    transactionID
    fromAccount
    toAccount
    transactionType
    amountInMinorUnits
    note
    prev
    next
END STRUCT
```

### Initialize the lists
```text
CONSTRUCTOR AccountDLL
    head = NULL
    tail = NULL
END CONSTRUCTOR

CONSTRUCTOR TransactionDLL
    head = NULL
    tail = NULL
END CONSTRUCTOR
```

### Check whether a list is empty
```text
FUNCTION isEmpty
    RETURN head == NULL
END FUNCTION
```

---

## Part B — All insertion algorithms

### Insert account at beginning
```text
FUNCTION insertAccountBeginning(newNode)
    IF head == NULL
        head = newNode
        tail = newNode
    ELSE
        newNode.next = head
        head.prev = newNode
        head = newNode
    END IF
END FUNCTION
```

### Insert account at end (tail insertion)
```text
FUNCTION insertAccountEnd(newNode)
    IF head == NULL
        head = newNode
        tail = newNode
    ELSE
        newNode.prev = tail
        tail.next = newNode
        tail = newNode
    END IF
END FUNCTION
```

### Insert after a known account node
```text
FUNCTION insertAfter(target, newNode)
    IF target == NULL
        RETURN FAILURE
    END IF
    newNode.prev = target
    newNode.next = target.next
    IF target.next != NULL
        target.next.prev = newNode
    ELSE
        tail = newNode
    END IF
    target.next = newNode
    RETURN SUCCESS
END FUNCTION
```

### Insert before a known account node
```text
FUNCTION insertBefore(target, newNode)
    IF target == NULL
        RETURN FAILURE
    END IF
    newNode.next = target
    newNode.prev = target.prev
    IF target.prev != NULL
        target.prev.next = newNode
    ELSE
        head = newNode
    END IF
    target.prev = newNode
    RETURN SUCCESS
END FUNCTION
```

### Insert at a one-based position
```text
FUNCTION insertAtPosition(position, newNode)
    IF position < 1
        RETURN FAILURE
    END IF
    IF position == 1
        insertAccountBeginning(newNode)
        RETURN SUCCESS
    END IF
    current = head
    index = 1
    WHILE current != NULL AND index < position
        current = current.next
        index = index + 1
    END WHILE
    IF current == NULL
        IF index == position
            insertAccountEnd(newNode)
            RETURN SUCCESS
        END IF
        RETURN FAILURE
    END IF
    insertBefore(current, newNode)
    RETURN SUCCESS
END FUNCTION
```

Transaction records are appended at the tail using the same pointer logic.

---

## Part C — Traversal, search, update, and count

### Forward traversal
```text
FUNCTION displayForward
    current = head
    WHILE current != NULL
        DISPLAY current record
        current = current.next
    END WHILE
END FUNCTION
```

### Backward traversal
```text
FUNCTION displayBackward
    current = tail
    WHILE current != NULL
        DISPLAY current record
        current = current.prev
    END WHILE
END FUNCTION
```

### Linear search by account number
```text
FUNCTION searchAccount(number)
    current = head
    WHILE current != NULL
        IF current.accountNumber == number
            RETURN current
        END IF
        current = current.next
    END WHILE
    RETURN NULL
END FUNCTION
```

### Update customer name
```text
FUNCTION updateCustomerName(number, newName)
    account = searchAccount(number)
    IF account == NULL
        RETURN FAILURE
    END IF
    account.customerName = newName
    RETURN SUCCESS
END FUNCTION
```

### Count accounts
```text
FUNCTION countAccounts
    count = 0
    current = head
    WHILE current != NULL
        count = count + 1
        current = current.next
    END WHILE
    RETURN count
END FUNCTION
```

---

## Part D — Deletion

### Delete a known account node
```text
FUNCTION deleteNode(node)
    IF node == NULL
        RETURN FAILURE
    END IF
    IF node.prev != NULL
        node.prev.next = node.next
    ELSE
        head = node.next
    END IF
    IF node.next != NULL
        node.next.prev = node.prev
    ELSE
        tail = node.prev
    END IF
    DELETE node
    RETURN SUCCESS
END FUNCTION
```

### Delete by account number
```text
FUNCTION deleteByAccountNumber(number)
    node = searchAccount(number)
    IF node == NULL
        RETURN FAILURE
    END IF
    RETURN deleteNode(node)
END FUNCTION
```

The pointer relinking handles deleting the only node, the head, the tail, or a middle node.

For real banking, closing/deactivating an account is normally preferred to physically deleting its financial record.

---

## Part E — Advanced DLL algorithms

### Find middle node
```text
FUNCTION findMiddle(first)
    slow = first
    fast = first
    WHILE fast != NULL AND fast.next != NULL
        slow = slow.next
        fast = fast.next.next
    END WHILE
    RETURN slow
END FUNCTION
```

### Merge two lists in ascending balance order
```text
FUNCTION mergeByBalance(left, right)
    IF left == NULL
        RETURN right
    END IF
    IF right == NULL
        RETURN left
    END IF

    IF left.balance <= right.balance
        result = left
        result.next = mergeByBalance(left.next, right)
    ELSE
        result = right
        result.next = mergeByBalance(left, right.next)
    END IF

    result.next.prev = result, when result.next is not NULL
    result.prev = NULL
    RETURN result
END FUNCTION
```

### Merge sort
```text
FUNCTION mergeSort(first)
    IF first == NULL OR first.next == NULL
        RETURN first
    END IF

    middle = findMiddle(first)
    rightStart = middle.next
    middle.next = NULL
    rightStart.prev = NULL

    left = mergeSort(first)
    right = mergeSort(rightStart)

    RETURN mergeByBalance(left, right)
END FUNCTION
```

After sorting, walk from the new head to set the tail. The sort relinks nodes directly; it does not copy records into an array or vector.

### Reverse DLL
```text
FUNCTION reverseList
    current = head
    WHILE current != NULL
        temporary = current.prev
        current.prev = current.next
        current.next = temporary
        current = current.prev
    END WHILE
    SWAP head AND tail
END FUNCTION
```

---

## Part F — Banking operations

### Register customer
```text
FUNCTION registerCustomer(number, name, password, openingBalance)
    IF number <= 0 OR name is empty OR password is empty OR openingBalance < 0
        RETURN FAILURE
    END IF
    IF searchAccount(number) != NULL
        RETURN FAILURE
    END IF
    CREATE account node
    INSERT node at tail
    RECORD opening transaction if openingBalance > 0
    RETURN SUCCESS
END FUNCTION
```

### Login
```text
FUNCTION login(number, password)
    account = searchAccount(number)
    IF account == NULL OR account.active == FALSE
        RETURN FAILURE
    END IF
    IF account.passwordForDemo != password
        RETURN FAILURE
    END IF
    RETURN account
END FUNCTION
```

### Deposit
```text
FUNCTION deposit(number, amount)
    account = searchAccount(number)
    VALIDATE account exists and active
    VALIDATE amount > 0
    account.balance = account.balance + amount
    APPEND deposit transaction
    RETURN SUCCESS
END FUNCTION
```

### Withdraw
```text
FUNCTION withdraw(number, amount)
    account = searchAccount(number)
    VALIDATE account exists and active
    VALIDATE amount > 0
    VALIDATE account.balance >= amount
    account.balance = account.balance - amount
    APPEND withdrawal transaction
    RETURN SUCCESS
END FUNCTION
```

### Transfer
```text
FUNCTION transfer(fromNumber, toNumber, amount)
    sender = searchAccount(fromNumber)
    receiver = searchAccount(toNumber)
    VALIDATE both accounts exist and are active
    VALIDATE sender and receiver are different
    VALIDATE amount > 0
    VALIDATE sender.balance >= amount

    BEGIN database transaction in a real database
        sender.balance = sender.balance - amount
        receiver.balance = receiver.balance + amount
        APPEND transfer record
    COMMIT database transaction

    In an in-memory teaching program, validate everything before changing either balance.
END FUNCTION
```

### Transaction history
```text
FUNCTION displayHistory(accountNumber)
    current = transactionHead
    WHILE current != NULL
        IF current.fromAccount == accountNumber OR current.toAccount == accountNumber
            DISPLAY transaction
        END IF
        current = current.next
    END WHILE
END FUNCTION
```

---

## Part G — Advanced banking requirements

### Close account
```text
FUNCTION closeAccount(number)
    account = searchAccount(number)
    IF account == NULL
        RETURN FAILURE
    END IF
    IF account.balance != 0
        RETURN FAILURE
    END IF
    account.active = FALSE
    RETURN SUCCESS
END FUNCTION
```

### Search transaction
```text
FUNCTION searchTransaction(id)
    current = transactionHead
    WHILE current != NULL
        IF current.transactionID == id
            RETURN current
        END IF
        current = current.next
    END WHILE
    RETURN NULL
END FUNCTION
```

### Transaction sorting
```text
FUNCTION sortTransactionsByAmount
    APPLY DLL MERGE SORT using transaction amount as comparison key
    RECONNECT prev and next pointers
END FUNCTION
```

### Statistics
```text
FUNCTION statistics
    count = 0
    activeCount = 0
    totalBalance = 0
    current = accountHead

    WHILE current != NULL
        count = count + 1
        IF current.active
            activeCount = activeCount + 1
            totalBalance = totalBalance + current.balance
        END IF
        current = current.next
    END WHILE

    DISPLAY count, activeCount, totalBalance
END FUNCTION
```

### Input validation
```text
FUNCTION validateAmount(amount)
    IF amount <= 0
        RETURN FAILURE
    END IF
    RETURN SUCCESS
END FUNCTION
```

### Save records to file
```text
FUNCTION saveAccounts
    OPEN accounts file for writing
    current = accountHead
    WHILE current != NULL
        WRITE account fields
        current = current.next
    END WHILE
    CLOSE file
END FUNCTION
```

### Load records from file
```text
FUNCTION loadAccounts
    OPEN accounts file for reading
    WHILE another complete record can be read
        READ fields
        CREATE account node
        INSERT node at tail
    END WHILE
    CLOSE file
END FUNCTION
```

### Memory cleanup
```text
FUNCTION clearAccounts
    current = accountHead
    WHILE current != NULL
        nextNode = current.next
        DELETE current
        current = nextNode
    END WHILE
    head = NULL
    tail = NULL
END FUNCTION
```

Use equivalent cleanup for the transaction DLL.
