from data import user

def get_message():
    return f"{user['greeting']} {user['name']}"
