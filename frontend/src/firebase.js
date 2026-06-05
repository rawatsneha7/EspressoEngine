import { initializeApp } from "firebase/app";
import { getAuth, GoogleAuthProvider } from "firebase/auth";

// Ye config aapne image_7993d4.png mein dekha tha
const firebaseConfig = {
  apiKey: "AIzaSyBwx88ux7b1mJYgpcef5bKDTSWSIArTZo",
  authDomain: "dashboard-660bf.firebaseapp.com",
  projectId: "dashboard-660bf",
  storageBucket: "dashboard-660bf.firebasestorage.app",
  messagingSenderId: "103334257511",
  appId: "1:103334257511:web:90e2660de5220c9e1f21c2"
};

// Firebase ko initialize karein
const app = initializeApp(firebaseConfig);

// Authentication aur Providers ko export karein
export const auth = getAuth(app);
export const googleProvider = new GoogleAuthProvider();