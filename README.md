# Password Manager
A command-line password manager written in C++ that demonstrates secure design principles such as encryption, password hashing, and safe data handling.

## Features
- Master password authentication
- Add new credentials
- List stored services
- Retrieve credentials
- Delete credentials
- Persistent storage across sessions

## Demo


https://github.com/user-attachments/assets/af510c77-a488-47d9-bb12-5182b85fd402

## Secure Design
### Password Protection
- Master password is hashed using SHA-256
- Prevents unauthorized access
### Encryption
- Vault data is encrypted before being written to disk
- Encryption key is derived from the master password
