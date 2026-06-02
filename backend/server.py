#!/usr/bin/env python3
"""
Simple HTTP Server for Pharmacy Dispenser System
Allows website to read/write JSON files in the data folder
"""

from http.server import HTTPServer, SimpleHTTPRequestHandler
import json
import os
from urllib.parse import urlparse, parse_qs
import sys

class PharmacyHandler(SimpleHTTPRequestHandler):
    
    def translate_path(self, path):
        """Override to serve files from parent directory"""
        # Get the parent directory (pharmacy_dispenser)
        root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        
        # Parse the path
        path = path.split('?', 1)[0]
        path = path.split('#', 1)[0]
        path = path.lstrip('/')
        
        # Combine root with requested path
        full_path = os.path.join(root, path)
        
        return full_path
    
    def do_GET(self):
        """Handle GET requests - Serve files and read JSON data"""
        parsed_path = urlparse(self.path)
        
        # Handle JSON read requests via API
        if parsed_path.path.startswith('/api/read'):
            params = parse_qs(parsed_path.query)
            filename = params.get('file', [''])[0]
            
            if filename:
                self.read_json(filename)
            else:
                self.send_error(400, "Missing file parameter")
        else:
            # Serve static files (HTML, CSS, JS)
            super().do_GET()
    
    def do_POST(self):
        """Handle POST requests - Write JSON data"""
        if self.path == '/api/write':
            content_length = int(self.headers['Content-Length'])
            post_data = self.rfile.read(content_length)
            
            try:
                data = json.loads(post_data.decode('utf-8'))
                filename = data.get('filename')
                content = data.get('content')
                
                if filename and content:
                    self.write_json(filename, content)
                else:
                    self.send_error(400, "Missing filename or content")
            except Exception as e:
                self.send_error(500, str(e))
        else:
            self.send_error(404)
    
    def read_json(self, filename):
        """Read JSON file from data folder"""
        # Get the parent directory (pharmacy_dispenser)
        root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        filepath = os.path.join(root, 'data', filename)
        
        try:
            if os.path.exists(filepath):
                with open(filepath, 'r', encoding='utf-8') as f:
                    content = f.read()
                
                self.send_response(200)
                self.send_header('Content-Type', 'application/json')
                self.send_header('Access-Control-Allow-Origin', '*')
                self.end_headers()
                self.wfile.write(content.encode('utf-8'))
            else:
                # Return empty structure if file doesn't exist
                if 'stock' in filename:
                    empty = json.dumps({'medicines': []})
                elif 'prescription' in filename:
                    empty = json.dumps({'prescriptions': []})
                elif 'transaction' in filename:
                    empty = json.dumps({'transactions': []})
                elif 'graph' in filename:
                    empty = json.dumps({'rooms': [], 'connections': []})
                else:
                    empty = json.dumps({})
                
                self.send_response(200)
                self.send_header('Content-Type', 'application/json')
                self.send_header('Access-Control-Allow-Origin', '*')
                self.end_headers()
                self.wfile.write(empty.encode('utf-8'))
        except Exception as e:
            print(f"Error reading {filename}: {e}")
            self.send_error(500, str(e))
    
    def write_json(self, filename, content):
        """Write JSON file to data folder"""
        # Get the parent directory (pharmacy_dispenser)
        root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        filepath = os.path.join(root, 'data', filename)
        
        try:
            # Create data directory if it doesn't exist
            os.makedirs(os.path.dirname(filepath), exist_ok=True)
            
            with open(filepath, 'w', encoding='utf-8') as f:
                json.dump(content, f, indent=2)
            
            self.send_response(200)
            self.send_header('Content-Type', 'application/json')
            self.send_header('Access-Control-Allow-Origin', '*')
            self.end_headers()
            response = json.dumps({'status': 'success', 'message': 'Data saved successfully'})
            self.wfile.write(response.encode('utf-8'))
            
            print(f"✓ Saved {filename}")
        except Exception as e:
            print(f"Error writing {filename}: {e}")
            self.send_error(500, str(e))
    
    def do_OPTIONS(self):
        """Handle CORS preflight requests"""
        self.send_response(200)
        self.send_header('Access-Control-Allow-Origin', '*')
        self.send_header('Access-Control-Allow-Methods', 'GET, POST, OPTIONS')
        self.send_header('Access-Control-Allow-Headers', 'Content-Type')
        self.end_headers()
    
    def log_message(self, format, *args):
        """Override to provide cleaner logs"""
        if not self.path.startswith('/api/'):
            print(f"[{self.log_date_time_string()}] {format % args}")

def run_server(port=8000):
    """Start the server"""
    # Change to the parent directory (pharmacy_dispenser)
    script_dir = os.path.dirname(os.path.abspath(__file__))
    parent_dir = os.path.dirname(script_dir)
    os.chdir(parent_dir)
    
    server_address = ('', port)
    httpd = HTTPServer(server_address, PharmacyHandler)
    
    print("=" * 70)
    print("  🏥 PHARMACY DISPENSER WEB SERVER")
    print("=" * 70)
    print(f"  📡 Server running at: http://localhost:{port}")
    print(f"  🌐 Open in browser: http://localhost:{port}/frontend/index.html")
    print("=" * 70)
    print(f"  📁 Working directory: {os.getcwd()}")
    print(f"  📂 Data folder: {os.path.join(os.getcwd(), 'data')}")
    print(f"  🌐 Frontend folder: {os.path.join(os.getcwd(), 'frontend')}")
    print("=" * 70)
    print("  ℹ️  Press Ctrl+C to stop the server")
    print("=" * 70)
    print()
    
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        print("\n\n✓ Server stopped successfully.")
        sys.exit(0)

if __name__ == '__main__':
    run_server(8000)