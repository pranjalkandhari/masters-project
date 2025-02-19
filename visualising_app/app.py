from flask import Flask, render_template, request
import os
import json

app = Flask(__name__)

DATA_DIR = 'outputs'  # folder containing the data files

def get_file_list():
    """Returns a sorted list of filenames in the DATA_DIR folder."""
    files = []
    for file in os.listdir(DATA_DIR):
        full_path = os.path.join(DATA_DIR, file)
        if os.path.isfile(full_path):
            files.append(file)
    return sorted(files)

def parse_file(filename):
    """
    Parses the selected file.
    
    File format:
      - Line 1: "k = <Value of k>" (number of highlighted nodes)
      - Line 2: "V = <Value of vertices>" (total number of vertices)
      - Next k lines: each contains a node id (as a string) to be highlighted.
      - Next V lines: each contains "node_id latitude longitude" (space separated)
    """
    filepath = os.path.join(DATA_DIR, filename)
    with open(filepath, 'r') as f:
        lines = f.readlines()
    
    # Remove any extra whitespace/newlines
    lines = [line.strip() for line in lines if line.strip()]
    
    # Parse header values
    try:
        k = int(lines[0].split('=')[1].strip())
        V = int(lines[1].split('=')[1].strip())
    except Exception as e:
        raise ValueError(f"Error parsing header values in {filename}: {e}")
    
    # Get the highlighted node IDs (as strings)
    highlighted_ids = set(lines[2:2+k])
    
    # Get vertices (each with node_id, latitude, longitude)
    vertices = []
    for line in lines[2+k:2+k+V]:
        parts = line.split()
        if len(parts) != 3:
            continue  # or raise an error if preferred
        node_id, lat, lon = parts
        try:
            lat = float(lat)
            lon = float(lon)
        except Exception as e:
            continue  # or raise an error
        vertices.append({
            'node_id': node_id,
            'lat': lat,
            'lon': lon,
            'highlighted': node_id in highlighted_ids
        })
    
    edges = []
    for line in lines[2+k+V:]:
        source_str, target_str = line.split()
        source = int(source_str)
        target = int(target_str)
        edges.append({'source': source, 'target': target})
    #print(edges)
    return vertices, edges

@app.route('/', methods=['GET', 'POST'])
def index():
    file_list = get_file_list()
    selected_file = None
    vertices = []
    
    # Process form submission
    if request.method == 'POST':
        selected_file = request.form.get('filename')
        if selected_file:
            try:
                vertices, edges = parse_file(selected_file)
            except Exception as e:
                print(f"Error: {e}")
    
    # If no file is chosen, default to the first one in the list (if available)
    if not selected_file and file_list:
        selected_file = file_list[0]
        try:
            vertices, edges = parse_file(selected_file)
        except Exception as e:
            print(f"Error: {e}")
    
    # Pass the data to the template as JSON (for easy use in JavaScript)
    data = {"vertices": vertices, "edges": edges}
    return render_template('index.html', 
                           file_list=file_list,
                           selected_file=selected_file,
                           data=data)

if __name__ == '__main__':
    app.run(debug=True)
