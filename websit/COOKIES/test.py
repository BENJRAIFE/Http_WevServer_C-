#!/usr/bin/env python3
"""
Cookie Theme Mode Tester
A script to test dark mode and light mode cookies functionality
Now supports returning real HTTP Set-Cookie headers for CGI/server use.
"""

import http.cookies
from datetime import datetime, timedelta
from typing import Dict, Optional

class ThemeCookieTester:
    def __init__(self):
        self.cookies = http.cookies.SimpleCookie()
        self.theme_cookie_name = "theme_preference"
        
    def set_theme_cookie(self, theme: str, expires_days: int = 30, return_header: bool = False) -> bool or str:
        """
        Set theme cookie (dark or light mode)
        
        Args:
            theme: 'dark' or 'light'
            expires_days: Cookie expiration in days
            return_header: If True, return the Set-Cookie header string
            
        Returns:
            bool or str: Success status or header string
        """
        if theme not in ['dark', 'light']:
            print(f"❌ Invalid theme: {theme}. Must be 'dark' or 'light'")
            return False
            
        self.cookies[self.theme_cookie_name] = theme
        self.cookies[self.theme_cookie_name]['expires'] = (
            datetime.utcnow() + timedelta(days=expires_days)
        ).strftime("%a, %d %b %Y %H:%M:%S GMT")
        self.cookies[self.theme_cookie_name]['path'] = "/"
        self.cookies[self.theme_cookie_name]['secure'] = True
        self.cookies[self.theme_cookie_name]['httponly'] = False  # Allow JS access
        
        print(f"✅ Theme cookie set to: {theme}")
        
        if return_header:
            return self.get_set_cookie_header()
        return True
        
    def get_theme_cookie(self) -> Optional[str]:
        """Retrieve current theme from cookies"""
        if self.theme_cookie_name in self.cookies:
            theme = self.cookies[self.theme_cookie_name].value
            print(f"🔍 Retrieved theme: {theme}")
            return theme
        else:
            print("🔍 No theme cookie found")
            return None
            
    def delete_theme_cookie(self, return_header: bool = False) -> bool or str:
        """
        Delete theme cookie
        
        Args:
            return_header: If True, return the Set-Cookie header string
            
        Returns:
            bool or str: Success status or header string
        """
        if self.theme_cookie_name in self.cookies:
            self.cookies[self.theme_cookie_name] = ""
            self.cookies[self.theme_cookie_name]['expires'] = (
                datetime.utcnow() - timedelta(days=1)
            ).strftime("%a, %d %b %Y %H:%M:%S GMT")
            self.cookies[self.theme_cookie_name]['path'] = "/"
            self.cookies[self.theme_cookie_name]['secure'] = True
            self.cookies[self.theme_cookie_name]['httponly'] = False
            
            print("🗑️ Theme cookie deleted")
            if return_header:
                return self.get_set_cookie_header()
            return True
        else:
            print("🗑️ No theme cookie to delete")
            return False

    def get_set_cookie_header(self) -> str:
        """Return the current Set-Cookie header string for HTTP response"""
        output = []
        for morsel in self.cookies.values():
            output.append(morsel.OutputString())
        return "Set-Cookie: " + "; ".join(output) if output else ""
        
    def toggle_theme(self) -> str:
        """Toggle between dark and light theme"""
        current_theme = self.get_theme_cookie()
        
        if current_theme == 'dark':
            new_theme = 'light'
        elif current_theme == 'light':
            new_theme = 'dark'
        else:
            new_theme = 'light'
            
        self.set_theme_cookie(new_theme)
        print(f"🔄 Toggled theme: {current_theme or 'none'} → {new_theme}")
        return new_theme
        
    def get_cookie_info(self) -> Dict:
        """Get detailed cookie information"""
        if self.theme_cookie_name not in self.cookies:
            return {"exists": False}
            
        cookie = self.cookies[self.theme_cookie_name]
        return {
            "exists": True,
            "value": cookie.value,
            "expires": cookie.get("expires", "Session"),
            "path": cookie.get("path", "/"),
            "secure": cookie.get("secure", False),
            "httponly": cookie.get("httponly", False)
        }
        
    def print_cookie_details(self):
        """Print formatted cookie information"""
        info = self.get_cookie_info()
        
        print("\n📊 Cookie Details:")
        print("-" * 40)
        
        if not info["exists"]:
            print("No theme cookie exists")
            return
            
        for key, value in info.items():
            if key != "exists":
                print(f"{key.capitalize()}: {value}")
        print("-" * 40)

def run_tests():
    """Run comprehensive cookie tests"""
    print("🧪 Starting Cookie Theme Mode Tests")
    print("=" * 50)
    
    tester = ThemeCookieTester()
    
    # Test 1: Set dark mode
    print("\n1️⃣ Test: Setting Dark Mode")
    tester.set_theme_cookie('dark')
    tester.print_cookie_details()
    
    # Test 2: Get current theme
    print("\n2️⃣ Test: Getting Current Theme")
    current = tester.get_theme_cookie()
    assert current == 'dark', f"Expected 'dark', got '{current}'"
    print("✅ Test passed")
    
    # Test 3: Toggle to light mode
    print("\n3️⃣ Test: Toggle to Light Mode")
    new_theme = tester.toggle_theme()
    assert new_theme == 'light', f"Expected 'light', got '{new_theme}'"
    print("✅ Test passed")
    
    # Test 4: Toggle back to dark mode
    print("\n4️⃣ Test: Toggle to Dark Mode")
    new_theme = tester.toggle_theme()
    assert new_theme == 'dark', f"Expected 'dark', got '{new_theme}'"
    print("✅ Test passed")
    
    # Test 5: Invalid theme test
    print("\n5️⃣ Test: Invalid Theme")
    success = tester.set_theme_cookie('invalid_theme')
    assert not success, "Expected failure for invalid theme"
    print("✅ Test passed")
    
    # Test 6: Delete cookie
    print("\n6️⃣ Test: Delete Cookie")
    tester.delete_theme_cookie()
    theme_after_delete = tester.get_theme_cookie()
    print("✅ Test completed")
    
    # Test 7: Toggle when no cookie exists
    print("\n7️⃣ Test: Toggle When No Cookie")
    tester.cookies.clear()
    new_theme = tester.toggle_theme()
    assert new_theme == 'light', f"Expected 'light' (default), got '{new_theme}'"
    print("✅ Test passed")
    
    print("\n🎉 All tests completed successfully!")
    print("=" * 50)

def interactive_demo():
    """Interactive demo for manual testing"""
    print("\n🎮 Interactive Cookie Demo")
    print("Commands: dark, light, toggle, show, delete, quit")
    
    tester = ThemeCookieTester()
    
    while True:
        cmd = input("\n> ").strip().lower()
        
        if cmd == 'quit':
            break
        elif cmd == 'dark':
            tester.set_theme_cookie('dark')
        elif cmd == 'light':
            tester.set_theme_cookie('light')
        elif cmd == 'toggle':
            tester.toggle_theme()
        elif cmd == 'show':
            tester.print_cookie_details()
        elif cmd == 'delete':
            tester.delete_theme_cookie()
        elif cmd == '':
            continue
        else:
            print("Unknown command. Use: dark, light, toggle, show, delete, quit")

if __name__ == "__main__":
    # Run automated tests
    run_tests()
    
    # Optionally run interactive demo
    response = input("\nRun interactive demo? (y/n): ").strip().lower()
    if response == 'y':
        interactive_demo()
    
    print("\n👋 Cookie testing complete!")
