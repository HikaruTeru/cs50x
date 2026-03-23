words = set()
def check(word):
    if word.lower() in words:   
        return True
    else:
        return False

def load(dictionary):
    file = open(dictionary, "r") 
    for line in file:
        word = line.rstrip()    
        words.add(word) 
    file.close() 
    return True  

def size():
    return len(words)

def unload():   
    return True



words = set()

def load(dictionary):
    try:
        with open(dictionary, "r") as file:
            words.update(line.rstrip() for line in file)
        return True
    except FileNotFoundError:
        return False

def check(word):
    return word.lower() in words

def size():
    return len(words)

def unload():
    return True
