-- Supabase SQL: create members and images tables
create table if not exists members (
  id serial primary key,
  email text not null unique,
  password text not null,
  created_at timestamptz default now()
);

create table if not exists images (
  id serial primary key,
  member_id integer references members(id) on delete cascade,
  filename text,
  data text, -- base64 encoded image
  mime text,
  created_at timestamptz default now()
);

grant select, insert, update, delete on members to anon;
grant select, insert, update, delete on images to anon;
