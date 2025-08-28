# graffit-social-network
C implementation of a simple social network with users, friendships, brands, and recommendations. 
# Graffit - Social Network & Brand Recommendation

It simulates a small social network where users can connect as friends, follow brands, and receive friend/brand recommendations.

## 📌 Features
- **User Management**
  - Create and delete users
  - Add or remove friendships
  - Track mutual friends and degrees of connection (BFS)

- **Brand Management**
  - Users can follow or unfollow brands
  - Brand adjacency matrix to store brand similarities
  - Compute mutual brands between users

- **Recommendation System**
  - Suggest friends based on shared brand interests
  - Suggest brands based on existing follow + brand similarity

## 🗂️ File Structure
- `graffit.c` → Main implementation of social network & recommendation system
- `Quad.c`, `imgUtils.c`, `test.c`, `graffit_test_driver.c`, `graffit_interactive_driver.c`
- `README.md` → Documentation (this file)

## ⚙️ Compilation
To compile the Graffit project:
```bash
gcc graffit.c -o graffit
